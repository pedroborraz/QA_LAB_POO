#ifndef LAB_QA_U2_IAUDITAVEL_HPP
#define LAB_QA_U2_IAUDITAVEL_HPP

#include <string>

namespace LAB_QA_U2 {

// interface para o que pode ser auditado
class IAuditavel {
public:
    virtual ~IAuditavel() = default;

    virtual std::string obterRegistroRastreabilidade() const = 0;
    virtual bool atendeRequisitosNorma(const std::string& normaRegulamentar) const = 0;
};

} // namespace LAB_QA_U2

#endif // LAB_QA_U2_IAUDITAVEL_HPP
