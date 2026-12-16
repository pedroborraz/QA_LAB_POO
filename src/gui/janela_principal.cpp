#include "janela_principal.hpp"

#include "LAB_QA_U2/ensaio_umidade.hpp"
#include "LAB_QA_U2/erros.hpp"

#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QMessageBox>
#include <QPushButton>
#include <QVBoxLayout>
#include <memory>
#include <string>
#include <variant>

using namespace LAB_QA_U2;

JanelaPrincipal::JanelaPrincipal(QWidget* parent)
    : QWidget(parent),
      campoLote(new QLineEdit(this)),
      campoUmidade(new QLineEdit(this)),
      botaoRegistrar(new QPushButton("Registrar Ensaio", this)),
      listaEnsaios(new QListWidget(this)),
      labelStatus(new QLabel("Pronto para registrar ensaios.", this)) {
    setWindowTitle("LAB_QA_U2 - Controle de Qualidade (Qt)");
    resize(560, 380);

    campoLote->setPlaceholderText("Codigo do lote (ex.: LOTE-01)");
    campoUmidade->setPlaceholderText("Umidade % (0 a 100)");

    auto* layoutEntrada = new QHBoxLayout();
    layoutEntrada->addWidget(campoLote);
    layoutEntrada->addWidget(campoUmidade);
    layoutEntrada->addWidget(botaoRegistrar);

    auto* layoutPrincipal = new QVBoxLayout(this);
    layoutPrincipal->addLayout(layoutEntrada);
    layoutPrincipal->addWidget(listaEnsaios);
    layoutPrincipal->addWidget(labelStatus);

    connect(botaoRegistrar, &QPushButton::clicked,
            this, &JanelaPrincipal::registrarEnsaio);
    connect(campoUmidade, &QLineEdit::returnPressed,
            this, &JanelaPrincipal::registrarEnsaio);
    connect(campoUmidade, &QLineEdit::textEdited,
            this, &JanelaPrincipal::conferirUmidade);
}

// enquanto digita, so avisa no status
void JanelaPrincipal::conferirUmidade() {
    const std::string entrada = campoUmidade->text().trimmed().toStdString();
    const auto resultado = interpretarTeorUmidade(entrada);

    if (std::holds_alternative<MotivoRecusaAmostra>(resultado)) {
        const std::string motivo(descrever(std::get<MotivoRecusaAmostra>(resultado)));
        labelStatus->setText(QString::fromStdString("Recusado: " + motivo));
    } else {
        labelStatus->setText("Valor de umidade valido.");
    }
}

void JanelaPrincipal::registrarEnsaio() {
    const std::string lote = campoLote->text().trimmed().toStdString();
    const std::string entradaUmidade = campoUmidade->text().trimmed().toStdString();
    const std::string codigoLote = lote.empty() ? "LOTE-GUI" : lote;

    try {
        const double umidade = exigirTeorUmidade(entradaUmidade);

        historico.adicionar(std::make_unique<EnsaioUmidade>(
            codigoLote, "Operador GUI", umidade));
        atualizarLista();

        campoUmidade->clear();
        labelStatus->setText(QString::fromStdString(
            "Registrado: " + codigoLote + " | " + obterRegistroRastreabilidade() +
            " | ISO_17025: " +
            (atendeRequisitosNorma("ISO_17025") ? "ATENDIDA" : "NAO ATENDIDA")));
    } catch (const ErroParametroInvalido& e) {
        const std::string motivo(descrever(e.getMotivo()));
        labelStatus->setText(QString::fromStdString("Recusado: " + motivo));
        QMessageBox::warning(this, "Entrada Invalida", QString::fromUtf8(e.what()));
    } catch (const ErroLaboratorio& e) {
        QMessageBox::critical(this, "Erro de Laboratorio", QString::fromUtf8(e.what()));
    }
}

void JanelaPrincipal::atualizarLista() {
    // refaz a lista a partir do historico
    listaEnsaios->clear();
    for (std::size_t i = 0; i < historico.size(); ++i) {
        const auto& ensaio = historico.obter(i);
        const std::string linha = ensaio->getCodigoLote() + " | " +
                                  ensaio->getTipoEnsaio() + " | " +
                                  (ensaio->avaliarConformidade() ? "APROVADO" : "REPROVADO");
        listaEnsaios->addItem(QString::fromStdString(linha));
    }
}

std::string JanelaPrincipal::obterRegistroRastreabilidade() const {
    return "GUI-Qt: " + std::to_string(historico.size()) + " ensaios em sessao";
}

bool JanelaPrincipal::atendeRequisitosNorma(const std::string& normaRegulamentar) const {
    return (normaRegulamentar == "RDC_ANVISA" || normaRegulamentar == "ISO_17025") &&
           historico.todosAprovados();
}
