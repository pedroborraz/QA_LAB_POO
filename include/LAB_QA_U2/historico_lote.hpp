#ifndef LAB_QA_U2_HISTORICO_LOTE_HPP
#define LAB_QA_U2_HISTORICO_LOTE_HPP

#include "LAB_QA_U2/ensaio_laboratorial.hpp"
#include "LAB_QA_U2/erros.hpp"
#include <cstddef>
#include <memory>
#include <optional>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

namespace LAB_QA_U2 {

// template de classe inteiramente definido no cabecalho
template <typename T>
class Historico : private std::vector<T> {
    // restricoes na definicao do template com razao de dominio
    static_assert(!std::is_reference_v<T>,
                  "Historico<T> nao aceita tipos por referencia: o registro do lote deve deter posse ou copia propria do dado, sem depender de referencia externa.");
    static_assert(std::is_move_constructible_v<T>,
                  "Historico<T> exige que T seja movivel para permitir realocacao segura dos registros no armazenamento interno.");

public:
    Historico() = default;
    ~Historico() = default;

    Historico(const Historico&) = delete;
    Historico& operator=(const Historico&) = delete;

    Historico(Historico&&) noexcept = default;
    Historico& operator=(Historico&&) noexcept = default;

    // reexposicao seletiva apenas de metodos de consulta
    using std::vector<T>::size;
    using std::vector<T>::empty;
    using std::vector<T>::cbegin;
    using std::vector<T>::cend;

    void adicionar(T item) {
        if constexpr (std::is_same_v<T, std::unique_ptr<EnsaioLaboratorial>>) {
            if (item != nullptr) {
                this->push_back(std::move(item));
            }
        } else {
            this->push_back(std::move(item));
        }
    }

    const T& obter(std::size_t indice) const {
        if (indice >= this->size()) {
            throw ErroLoteIndisponivel(indice);
        }
        return (*this)[indice];
    }

    // decisao em tempo de compilacao com if constexpr
    std::string descreverRegistro(std::size_t indice) const {
        const T& item = obter(indice);
        if constexpr (std::is_same_v<T, std::unique_ptr<EnsaioLaboratorial>>) {
            return item->emitirRelatorioCompleto();
        } else if constexpr (std::is_same_v<T, std::string>) {
            return item.empty() ? std::string("(ocorrencia vazia)") : item;
        }
    }

    // busca por chave onde ausencia e resposta esperada
    std::optional<std::size_t> buscarIndice(const std::string& chave) const {
        for (std::size_t i = 0; i < this->size(); ++i) {
            if constexpr (std::is_same_v<T, std::unique_ptr<EnsaioLaboratorial>>) {
                if ((*this)[i]->getCodigoLote() == chave) {
                    return i;
                }
            } else if constexpr (std::is_same_v<T, std::string>) {
                if ((*this)[i].find(chave) != std::string::npos) {
                    return i;
                }
            }
        }
        return std::nullopt;
    }

    // operacao especifica para o historico de ensaios
    bool todosAprovados() const {
        if constexpr (std::is_same_v<T, std::unique_ptr<EnsaioLaboratorial>>) {
            for (const auto& ensaio : *this) {
                if (!ensaio->avaliarConformidade()) {
                    return false;
                }
            }
            return true;
        } else {
            return !this->empty();
        }
    }
};

using HistoricoLote = Historico<std::unique_ptr<EnsaioLaboratorial>>;

} // namespace LAB_QA_U2

#endif // LAB_QA_U2_HISTORICO_LOTE_HPP
