#ifndef LAB_QA_U2_ENSAIO_MICROBIOLOGICO_HPP
#define LAB_QA_U2_ENSAIO_MICROBIOLOGICO_HPP

#include "LAB_QA_U2/ensaio_laboratorial.hpp"
#include "LAB_QA_U2/iauditavel.hpp"

namespace LAB_QA_U2 {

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

    // de EnsaioLaboratorial
    bool avaliarConformidade() const override;
    std::string gerarParecerTecnico() const override;
    std::string getTipoEnsaio() const override;

    // de IAuditavel
    std::string obterRegistroRastreabilidade() const override;
    bool atendeRequisitosNorma(const std::string& normaRegulamentar) const override;

    int getContagemColiformesUFC() const;
    bool hasPresencaSalmonella() const;
};

} // namespace LAB_QA_U2

#endif // LAB_QA_U2_ENSAIO_MICROBIOLOGICO_HPP
