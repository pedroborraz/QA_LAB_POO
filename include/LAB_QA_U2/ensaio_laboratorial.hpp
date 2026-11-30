#ifndef LAB_QA_U2_ENSAIO_LABORATORIAL_HPP
#define LAB_QA_U2_ENSAIO_LABORATORIAL_HPP

#include <iosfwd>
#include <string>

namespace LAB_QA_U2 {

// base abstrata polimorfica que nao pode ser copiada nem atribuida por valor
class EnsaioLaboratorial {
private:
    std::string codigoLote;
    std::string responsavelTecnico;

public:
    EnsaioLaboratorial(std::string lote, std::string responsavel);
    virtual ~EnsaioLaboratorial() = default;

    // base polimorfica nao se copia por valor
    EnsaioLaboratorial(const EnsaioLaboratorial&) = delete;
    EnsaioLaboratorial& operator=(const EnsaioLaboratorial&) = delete;

    // permitir movimento se necessario mas nao copia
    EnsaioLaboratorial(EnsaioLaboratorial&&) = default;
    EnsaioLaboratorial& operator=(EnsaioLaboratorial&&) = default;

    const std::string& getCodigoLote() const;
    const std::string& getResponsavelTecnico() const;

    // funcoes puramente virtuais
    virtual bool avaliarConformidade() const = 0;
    virtual std::string gerarParecerTecnico() const = 0;
    virtual std::string getTipoEnsaio() const = 0;

    // metodo nao virtual que chama as puras
    std::string emitirRelatorioCompleto() const;
};

// operador livre de saida
std::ostream& operator<<(std::ostream& os, const EnsaioLaboratorial& ensaio);

} // namespace LAB_QA_U2

#endif // LAB_QA_U2_ENSAIO_LABORATORIAL_HPP
