#ifndef LAB_QA_U2_IAUDITAVEL_HPP
#define LAB_QA_U2_IAUDITAVEL_HPP

#include <string>

namespace LAB_QA_U2 {

// interface pura apenas com funcoes puramente virtuais sem dados membros
class IAuditavel {
public:
    virtual ~IAuditavel() = default;

    virtual std::string obterRegistroRastreabilidade() const = 0;
    virtual bool atendeRequisitosNorma(const std::string& normaRegulamentar) const = 0;
};

} // namespace LAB_QA_U2

#endif // LAB_QA_U2_IAUDITAVEL_HPP
