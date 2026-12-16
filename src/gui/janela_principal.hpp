#ifndef LAB_QA_U2_JANELA_PRINCIPAL_HPP
#define LAB_QA_U2_JANELA_PRINCIPAL_HPP

#include "LAB_QA_U2/historico_lote.hpp"
#include "LAB_QA_U2/iauditavel.hpp"
#include <QWidget>
#include <string>

class QLabel;
class QLineEdit;
class QListWidget;
class QPushButton;

// QWidget tem que vir primeiro, senao o moc gera codigo errado
class JanelaPrincipal : public QWidget, public LAB_QA_U2::IAuditavel {
    Q_OBJECT

public:
    explicit JanelaPrincipal(QWidget* parent = nullptr);
    ~JanelaPrincipal() override = default;

    // de IAuditavel
    std::string obterRegistroRastreabilidade() const override;
    bool atendeRequisitosNorma(const std::string& normaRegulamentar) const override;

private slots:
    void registrarEnsaio();
    void conferirUmidade();

private:
    void atualizarLista();

    LAB_QA_U2::HistoricoLote historico;

    QLineEdit* campoLote;
    QLineEdit* campoUmidade;
    QPushButton* botaoRegistrar;
    QListWidget* listaEnsaios;
    QLabel* labelStatus;
};

#endif // LAB_QA_U2_JANELA_PRINCIPAL_HPP
