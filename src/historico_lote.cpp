#include "LAB_QA_U2/historico_lote.hpp"
#include <stdexcept>
#include <utility>

namespace LAB_QA_U2 {

void HistoricoLote::adicionarEnsaio(std::unique_ptr<EnsaioLaboratorial> ensaio) {
    if (!ensaio) {
        throw std::invalid_argument("Ensaio nulo nao pode ser adicionado ao historico do lote.");
    }
    push_back(std::move(ensaio));
}

const EnsaioLaboratorial& HistoricoLote::obterEnsaio(std::size_t indice) const {
    if (indice >= size()) {
        throw std::out_of_range("Indice de ensaio fora dos limites do historico.");
    }
    return *at(indice);
}

bool HistoricoLote::todosAprovados() const {
    for (const auto& ensaioPtr : *this) {
        if (!ensaioPtr->avaliarConformidade()) {
            return false;
        }
    }
    return true;
}

std::size_t HistoricoLote::contarNaoConformes() const {
    std::size_t total = 0;
    for (const auto& ensaioPtr : *this) {
        if (!ensaioPtr->avaliarConformidade()) {
            ++total;
        }
    }
    return total;
}

} // namespace LAB_QA_U2
