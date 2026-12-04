#include "LAB_QA_U2/contrato.hpp"

#include "LAB_QA_U2/ensaio_laboratorial.hpp"
#include "LAB_QA_U2/ensaio_umidade.hpp"
#include "LAB_QA_U2/ensaio_microbiologico.hpp"
#include "LAB_QA_U2/ensaio_cozimento.hpp"
#include "LAB_QA_U2/historico_lote.hpp"

#include <iostream>
#include <memory>
#include <vector>

int main() {
    using namespace LAB_QA_U2;

    // secao 1 acervo polimorfico
    std::cout << "=== 1. o acervo polimorfico ===" << std::endl;
    {
        // vetor de ponteiros unicos com tres tipos diferentes
        std::vector<std::unique_ptr<EnsaioLaboratorial>> acervo;
        acervo.reserve(3);

        acervo.push_back(std::make_unique<EnsaioUmidade>(
            "LT-MAC-2026-01", "Dra. Ana Silva (CRQ 1234)", 12.4, 13.0));

        acervo.push_back(std::make_unique<EnsaioMicrobiologico>(
            "LT-MAC-2026-01", "Dr. Bruno Castro (CRBio 5678)", 4, false, "BR-MAPA-9982"));

        acervo.push_back(std::make_unique<EnsaioCozimento>(
            "LT-MAC-2026-01", "Eng. Carlos Lima (CREA 9101)", 8.5, 4.8));

        // percorrido por ponteiro base sem if de tipo e sem dynamic cast
        for (const std::unique_ptr<EnsaioLaboratorial>& ensaioPtr : acervo) {
            std::cout << "  " << ensaioPtr->emitirRelatorioCompleto() << std::endl;
        }
    }

    std::cout << std::endl;

    // secao 2 operadores
    std::cout << "=== 2. os operadores ===" << std::endl;
    {
        // demonstracao do operador livre e operador membro
        EnsaioUmidade ensaioAmostra("LT-MAC-2026-02", "Dra. Ana Silva", 13.2, 13.0);

        std::cout << "  Antes da replica:  " << ensaioAmostra << std::endl;

        // operador membro acumulando nova medicao
        ensaioAmostra += 11.8;

        std::cout << "  Apos replica (+=): " << ensaioAmostra << std::endl;
    }

    std::cout << std::endl;

    // secao 3 contadores
    std::cout << "=== 3. os contadores ===" << std::endl;
    {
        // contadores em escopo local
        std::vector<std::unique_ptr<EnsaioUmidade>> ensaiosLocais;
        ensaiosLocais.push_back(std::make_unique<EnsaioUmidade>("LT-TEMP-01", "Tecnico A", 12.1));
        ensaiosLocais.push_back(std::make_unique<EnsaioUmidade>("LT-TEMP-02", "Tecnico B", 12.5));
        ensaiosLocais.push_back(std::make_unique<EnsaioUmidade>("LT-TEMP-03", "Tecnico C", 11.9));

        std::cout << "  dentro do escopo: ... vivos="
                  << EnsaioUmidade::getVivos()
                  << " criados="
                  << EnsaioUmidade::getCriados()
                  << std::endl;
    }
    // apos o escopo os objetos sao destruidos
    std::cout << "  depois do escopo: ... vivos="
              << EnsaioUmidade::getVivos()
              << std::endl;

    std::cout << std::endl;

    // secao 4 templates
    std::cout << "=== 4. os templates ===" << std::endl;
    {
        HistoricoLote historicoEnsaios;
        historicoEnsaios.adicionar(std::make_unique<EnsaioUmidade>(
            "LT-MAC-2026-03", "Dra. Ana Silva", 12.0, 13.0));
        historicoEnsaios.adicionar(std::make_unique<EnsaioCozimento>(
            "LT-MAC-2026-04", "Eng. Carlos Lima", 9.0, 4.2));

        Historico<std::string> historicoOcorrencias;
        historicoOcorrencias.adicionar("Calibracao da estufa conferida antes da batelada");
        historicoOcorrencias.adicionar("Amostra do lote LT-MAC-2026-03 lacrada");

        std::cout << "  HistoricoLote[0]: " << historicoEnsaios.descreverRegistro(0) << std::endl;
        std::cout << "  Historico<string>[0]: " << historicoOcorrencias.descreverRegistro(0) << std::endl;
        std::cout << "  CRTP EnsaioUmidade   -> vivos=" << EnsaioUmidade::vivos
                  << " criados=" << EnsaioUmidade::criados << std::endl;
        std::cout << "  CRTP EnsaioCozimento -> vivos=" << EnsaioCozimento::vivos
                  << " criados=" << EnsaioCozimento::criados << std::endl;
    }

    std::cout << std::endl;

    // secao 5 erros
    std::cout << "=== 5. os erros ===" << std::endl;
    {
        // variant com enum class com uma entrada boa e tres recusadas
        const std::string_view entradas[] = {"12.4", "", "-2.5", "115.0"};
        for (std::string_view entrada : entradas) {
            auto res = interpretarTeorUmidade(entrada);
            if (std::holds_alternative<double>(res)) {
                std::cout << "  interpretar('" << entrada << "') -> valido: "
                          << std::get<double>(res) << "%" << std::endl;
            } else {
                std::cout << "  interpretar('" << entrada << "') -> recusado: "
                          << descrever(std::get<MotivoRecusaAmostra>(res)) << std::endl;
            }
        }

        // optional onde ausencia e resposta esperada
        Historico<std::string> ocorrencias;
        ocorrencias.adicionar("Lote LT-01 liberado");
        auto achado = ocorrencias.buscarIndice("LT-99");
        std::cout << "  buscarIndice('LT-99'): "
                  << (achado.has_value() ? std::to_string(*achado) : std::string("nullopt"))
                  << std::endl;

        // par de promessas com a mesma entrada ruim
        const std::string_view entradaRuim = "-5.0";
        auto resp = interpretarTeorUmidade(entradaRuim);
        std::cout << "  par('" << entradaRuim << "') interpretar -> "
                  << descrever(std::get<MotivoRecusaAmostra>(resp)) << std::endl;
        try {
            (void)exigirTeorUmidade(entradaRuim);
        } catch (const ErroParametroInvalido& e) {
            std::cout << "  par('" << entradaRuim << "') exigir      -> excecao: "
                      << e.what() << std::endl;
        }
    }

    // ultima linha exigida somando os contadores crtp por tipo
    std::cout << "vivos=" << (EnsaioUmidade::vivos + EnsaioCozimento::vivos) << std::endl;

    return 0;
}
