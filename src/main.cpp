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

    // ultima linha exigida
    std::cout << "vivos=" << EnsaioUmidade::getVivos() << std::endl;

    return 0;
}
