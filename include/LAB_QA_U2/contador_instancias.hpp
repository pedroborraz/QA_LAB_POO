#ifndef LAB_QA_U2_CONTADOR_INSTANCIAS_HPP
#define LAB_QA_U2_CONTADOR_INSTANCIAS_HPP

namespace LAB_QA_U2 {

// base crtp para contagem de instancias vivas e criadas por tipo concreto
template <typename T>
class ContadorInstancias {
public:
    inline static int vivos = 0;
    inline static int criados = 0;

    static int getVivos() {
        return vivos;
    }

    static int getCriados() {
        return criados;
    }

protected:
    ContadorInstancias() {
        ++vivos;
        ++criados;
    }

    ContadorInstancias(const ContadorInstancias&) {
        ++vivos;
        ++criados;
    }

    ContadorInstancias(ContadorInstancias&&) noexcept {
        ++vivos;
        ++criados;
    }

    ContadorInstancias& operator=(const ContadorInstancias&) = default;
    ContadorInstancias& operator=(ContadorInstancias&&) noexcept = default;

    ~ContadorInstancias() {
        --vivos;
    }
};

} // namespace LAB_QA_U2

#endif // LAB_QA_U2_CONTADOR_INSTANCIAS_HPP
