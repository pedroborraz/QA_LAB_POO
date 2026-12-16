#ifndef LAB_QA_U2_ENSAIO_UMIDADE_HPP
#define LAB_QA_U2_ENSAIO_UMIDADE_HPP

#include "LAB_QA_U2/contador_instancias.hpp"
#include "LAB_QA_U2/ensaio_laboratorial.hpp"

namespace LAB_QA_U2 {

class EnsaioUmidade final : public EnsaioLaboratorial,
                            public ContadorInstancias<EnsaioUmidade> {
private:
    double percentualUmidade;
    double limiteMaximoPermitido;
    int quantidadeReplicas;

public:
    EnsaioUmidade(std::string lote, std::string responsavel,
                  double umidadePercentual, double limiteMaximo = 13.0);
    ~EnsaioUmidade() override = default;

    bool avaliarConformidade() const override;
    std::string gerarParecerTecnico() const override;
    std::string getTipoEnsaio() const override;

    double getPercentualUmidade() const;
    double getLimiteMaximoPermitido() const;
    int getQuantidadeReplicas() const;

    // soma uma replica e recalcula a media
    EnsaioUmidade& operator+=(double novaMedicao);
};

} // namespace LAB_QA_U2

#endif // LAB_QA_U2_ENSAIO_UMIDADE_HPP
