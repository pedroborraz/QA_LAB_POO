#ifndef LAB_QA_U2_HISTORICO_LOTE_HPP
#define LAB_QA_U2_HISTORICO_LOTE_HPP

#include "LAB_QA_U2/ensaio_laboratorial.hpp"
#include <memory>
#include <vector>

namespace LAB_QA_U2 {

// heranca privada explicita de vetor
class HistoricoLote : private std::vector<std::unique_ptr<EnsaioLaboratorial>> {
public:
    HistoricoLote() = default;
    ~HistoricoLote() = default;

    // nao permitir copia por causa de unique ptr
    HistoricoLote(const HistoricoLote&) = delete;
    HistoricoLote& operator=(const HistoricoLote&) = delete;

    HistoricoLote(HistoricoLote&&) = default;
    HistoricoLote& operator=(HistoricoLote&&) = default;

    // reexposicao seletiva apenas de metodos de consulta
    using std::vector<std::unique_ptr<EnsaioLaboratorial>>::size;
    using std::vector<std::unique_ptr<EnsaioLaboratorial>>::empty;
    using std::vector<std::unique_ptr<EnsaioLaboratorial>>::cbegin;
    using std::vector<std::unique_ptr<EnsaioLaboratorial>>::cend;

    // metodos do dominio do laboratorio
    void adicionarEnsaio(std::unique_ptr<EnsaioLaboratorial> ensaio);
    const EnsaioLaboratorial& obterEnsaio(std::size_t indice) const;
    bool todosAprovados() const;
    std::size_t contarNaoConformes() const;
};

} // namespace LAB_QA_U2

#endif // LAB_QA_U2_HISTORICO_LOTE_HPP
