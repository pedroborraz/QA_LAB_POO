#ifndef LAB_QA_U2_CONTRATO_HPP
#define LAB_QA_U2_CONTRATO_HPP

#include "LAB_QA_U2/ensaio_laboratorial.hpp"
#include "LAB_QA_U2/iauditavel.hpp"
#include "LAB_QA_U2/ensaio_umidade.hpp"
#include "LAB_QA_U2/ensaio_microbiologico.hpp"
#include "LAB_QA_U2/ensaio_cozimento.hpp"
#include "LAB_QA_U2/historico_lote.hpp"

#include <memory>
#include <type_traits>
#include <vector>

namespace LAB_QA_U2 {

// o contrato em tempo de compilacao apenas com static assert

// a base e abstrata
static_assert(std::is_abstract_v<EnsaioLaboratorial>,
              "Contrato violado: EnsaioLaboratorial deve ser uma classe abstrata.");

// a base tem destrutor virtual
static_assert(std::has_virtual_destructor_v<EnsaioLaboratorial>,
              "Contrato violado: EnsaioLaboratorial deve possuir destrutor virtual.");

// a base nao e copiavel por valor
static_assert(!std::is_copy_constructible_v<EnsaioLaboratorial> &&
              !std::is_copy_assignable_v<EnsaioLaboratorial>,
              "Contrato violado: EnsaioLaboratorial nao deve permitir copia por valor.");

// a interface pura nao tem dados membros
static_assert(std::is_abstract_v<IAuditavel> &&
              sizeof(IAuditavel) == sizeof(void*),
              "Contrato violado: IAuditavel deve ser interface pura sem nenhum dado membro.");

// as classes concretas nao sao abstratas e sao declaradas final
static_assert(!std::is_abstract_v<EnsaioUmidade> && std::is_final_v<EnsaioUmidade>,
              "Contrato violado: EnsaioUmidade deve ser concreta e final.");

static_assert(!std::is_abstract_v<EnsaioMicrobiologico> && std::is_final_v<EnsaioMicrobiologico>,
              "Contrato violado: EnsaioMicrobiologico deve ser concreta e final.");

static_assert(!std::is_abstract_v<EnsaioCozimento> && std::is_final_v<EnsaioCozimento>,
              "Contrato violado: EnsaioCozimento deve ser concreta e final.");

// a classe concreta converte para a base
static_assert(std::is_convertible_v<EnsaioUmidade*, EnsaioLaboratorial*>,
              "Contrato violado: EnsaioUmidade deve herdar publicamente de EnsaioLaboratorial.");

// a classe de heranca multipla deriva publicamente das duas bases
static_assert(std::is_base_of_v<EnsaioLaboratorial, EnsaioMicrobiologico> &&
              std::is_convertible_v<EnsaioMicrobiologico*, EnsaioLaboratorial*>,
              "Contrato violado: EnsaioMicrobiologico deve derivar publicamente de EnsaioLaboratorial.");

static_assert(std::is_base_of_v<IAuditavel, EnsaioMicrobiologico> &&
              std::is_convertible_v<EnsaioMicrobiologico*, IAuditavel*>,
              "Contrato violado: EnsaioMicrobiologico deve derivar publicamente de IAuditavel.");

// a classe com heranca privada deriva do conteiner mas nao converte para ele
using ContainerBase = std::vector<std::unique_ptr<EnsaioLaboratorial>>;

static_assert(std::is_base_of_v<ContainerBase, HistoricoLote>,
              "Contrato violado: HistoricoLote deve herdar do container da std.");

static_assert(!std::is_convertible_v<HistoricoLote*, ContainerBase*>,
              "Contrato violado: HistoricoLote nao deve converter publicamente para o container (heranca deve ser privada/protegida).");

} // namespace LAB_QA_U2

#endif // LAB_QA_U2_CONTRATO_HPP
