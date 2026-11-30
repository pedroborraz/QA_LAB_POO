#ifndef LAB_QA_U2_ENSAIO_MICROBIOLOGICO_HPP
#define LAB_QA_U2_ENSAIO_MICROBIOLOGICO_HPP

#include "LAB_QA_U2/ensaio_laboratorial.hpp"
#include "LAB_QA_U2/iauditavel.hpp"

namespace LAB_QA_U2 {

// classe concreta final com heranca multipla
class EnsaioMicrobiologico final : public EnsaioLaboratorial, public IAuditavel {
private:
    int contagemColiformesUFC;
    bool presencaSalmonella;
    std::string codigoSeloAuditoria;

public:
    EnsaioMicrobiologico(std::string lote, std::string responsavel,
                         int coliformesUFC, bool salmonella,
                         std::string seloAuditoria);
    ~EnsaioMicrobiologico() override = default;

    // sobrescritas de ensaio laboratorial
    bool avaliarConformidade() const override;
    std::string gerarParecerTecnico() const override;
    std::string getTipoEnsaio() const override;

    // sobrescritas da interface iauditavel
    std::string obterRegistroRastreabilidade() const override;
    bool atendeRequisitosNorma(const std::string& normaRegulamentar) const override;

    int getContagemColiformesUFC() const;
    bool hasPresencaSalmonella() const;
};

} // namespace LAB_QA_U2

#endif // LAB_QA_U2_ENSAIO_MICROBIOLOGICO_HPP
