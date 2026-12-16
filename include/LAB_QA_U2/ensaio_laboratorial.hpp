#ifndef LAB_QA_U2_ENSAIO_LABORATORIAL_HPP
#define LAB_QA_U2_ENSAIO_LABORATORIAL_HPP

#include <iosfwd>
#include <string>

namespace LAB_QA_U2 {

// classe base de todos os ensaios
class EnsaioLaboratorial {
private:
    std::string codigoLote;
    std::string responsavelTecnico;

public:
    EnsaioLaboratorial(std::string lote, std::string responsavel);
    virtual ~EnsaioLaboratorial() = default;

    // sem copia para evitar slicing
    EnsaioLaboratorial(const EnsaioLaboratorial&) = delete;
    EnsaioLaboratorial& operator=(const EnsaioLaboratorial&) = delete;

    EnsaioLaboratorial(EnsaioLaboratorial&&) = default;
    EnsaioLaboratorial& operator=(EnsaioLaboratorial&&) = default;

    const std::string& getCodigoLote() const;
    const std::string& getResponsavelTecnico() const;

    // cada tipo de ensaio tem o seu criterio
    virtual bool avaliarConformidade() const = 0;
    virtual std::string gerarParecerTecnico() const = 0;
    virtual std::string getTipoEnsaio() const = 0;

    // monta o texto usando as funcoes virtuais acima
    std::string emitirRelatorioCompleto() const;
};

std::ostream& operator<<(std::ostream& os, const EnsaioLaboratorial& ensaio);

} // namespace LAB_QA_U2

#endif // LAB_QA_U2_ENSAIO_LABORATORIAL_HPP
