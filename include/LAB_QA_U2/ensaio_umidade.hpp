#ifndef LAB_QA_U2_ENSAIO_UMIDADE_HPP
#define LAB_QA_U2_ENSAIO_UMIDADE_HPP

#include "LAB_QA_U2/ensaio_laboratorial.hpp"

namespace LAB_QA_U2 {

// classe concreta derivada de ensaio laboratorial marcada como final
class EnsaioUmidade final : public EnsaioLaboratorial {
private:
    double percentualUmidade;
    double limiteMaximoPermitido;
    int quantidadeReplicas;

    // contadores estaticos na classe concreta
    static int instanciasVivas;
    static int instanciasCriadas;

public:
    EnsaioUmidade(std::string lote, std::string responsavel,
                  double umidadePercentual, double limiteMaximo = 13.0);
    ~EnsaioUmidade() override;

    // sobrescritas com override
    bool avaliarConformidade() const override;
    std::string gerarParecerTecnico() const override;
    std::string getTipoEnsaio() const override;

    double getPercentualUmidade() const;
    double getLimiteMaximoPermitido() const;
    int getQuantidadeReplicas() const;

    // operador membro que altera o objeto da esquerda e retorna referencia
    EnsaioUmidade& operator+=(double novaMedicao);

    // metodos de consulta dos contadores
    static int getVivos();
    static int getCriados();
};

} // namespace LAB_QA_U2

#endif // LAB_QA_U2_ENSAIO_UMIDADE_HPP
