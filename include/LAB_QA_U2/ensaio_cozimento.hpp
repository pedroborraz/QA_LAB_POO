#ifndef LAB_QA_U2_ENSAIO_COZIMENTO_HPP
#define LAB_QA_U2_ENSAIO_COZIMENTO_HPP

#include "LAB_QA_U2/contador_instancias.hpp"
#include "LAB_QA_U2/ensaio_laboratorial.hpp"

namespace LAB_QA_U2 {

// terceira classe concreta para fechar os tres tipos polimorficos
class EnsaioCozimento final : public EnsaioLaboratorial,
                              public ContadorInstancias<EnsaioCozimento> {
private:
    double tempoCozimentoMinutos;
    double perdaSolidosPercentual;

public:
    EnsaioCozimento(std::string lote, std::string responsavel,
                    double tempoMinutos, double perdaSolidos);
    ~EnsaioCozimento() override = default;

    bool avaliarConformidade() const override;
    std::string gerarParecerTecnico() const override;
    std::string getTipoEnsaio() const override;

    double getTempoCozimentoMinutos() const;
    double getPerdaSolidosPercentual() const;
};

} // namespace LAB_QA_U2

#endif // LAB_QA_U2_ENSAIO_COZIMENTO_HPP
