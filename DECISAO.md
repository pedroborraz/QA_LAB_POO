# Decisões de Projeto Unidade II

## 1. Por que a base é abstrata?
A classe EnsaioLaboratorial modela a essência genérica de um ensaio analítico, possuindo como operações puramente virtuais avaliarConformidade(), gerarParecerTecnico() e getTipoEnsaio(). Essas operações não fazem sentido na base porque cada categoria de análise laboratorial possui critérios físico-químicos, microbiológicos ou sensoriais completamente distintos (como limites percentuais de umidade vs contagem de colônias bacterianas vs tempo de cozimento). Se tivessem um corpo padrão na base (por exemplo, retornando true ou texto vazio), ocorreria risco de aprovação silenciosa indevida de lotes contaminados ou fora de especificação caso uma nova classe derivada esquecesse de sobrescrever os métodos, violando o princípio fundamental da segurança e confiabilidade do controle de qualidade

## 2. Por que cada herança é da forma que é?
- **Herança Pública (EnsaioUmidade e EnsaioCozimento derivando de EnsaioLaboratorial):** Representa a relação semântica estrita de especialização "é-um", permitindo que qualquer rotina do laboratório trate ensaios de umidade e cozimento como instâncias polimórficas de ensaios laboratoriais substituíveis
- **Herança Múltipla Pública (EnsaioMicrobiologico derivando de EnsaioLaboratorial e IAuditavel):** O ensaio microbiológico "é-um" ensaio laboratorial e, ao mesmo tempo, "cumpre o contrato" de ser auditável segundo normas regulatórias de vigilância sanitária. A herança múltipla é limpa e segura porque IAuditavel é uma interface puramente abstrata sem atributos de estado, eliminando problemas de duplicação de dados
- **Herança Privada (HistoricoLote derivando privadamente de `std::vector<std::unique_ptr<EnsaioLaboratorial>>`):** Modela a relação "é-implementado-em-termos-de". O histórico do lote contém ensaios ordenados cronologicamente, mas não deve se comportar como um vetor arbitrário perante clientes externos. Foram deixadas de expor operações perigosas para integridade de auditoria, como insert() e emplace() no meio da coleção (ninguém deve inserir retroativamente ensaios passados), bem como pop_back(), erase() e clear() (registros laboratoriais são imutáveis e auditáveis, não podendo ser descartados ou apagados livremente). Expos apenas consulta segura (size, empty, cbegin, cend) via using

## 3. Quem é dono de quê?
A posse de cada ensaio laboratorial é exclusiva e explícita no sistema de tipos através de ponteiros inteligentes únicos `std::unique_ptr<EnsaioLaboratorial>`. O contêiner de armazenamento (std::vector ou HistoricoLote) assume a posse total de cada objeto alocado no heap, sendo responsável por sua destruição automática quando o contêiner sai de escopo ou é limpo. Nenhum operador new ou delete manual é empregado no projeto, todos os objetos dinâmicos são criados exclusivamente por meio de std::make_unique. Funções clientes que apenas inspecionam ensaios recebem referências constantes (const EnsaioLaboratorial&), assegurando transferência de acesso sem transferência indevida de posses

## 4. Por que cada operador é membro ou livre?
- **operator<< (Função Livre):** O operando a esquerda do operador de inserção em fluxo é um fluxo de saída (std::ostream&), que pertence à biblioteca padrão e não pode receber novos métodos membros na sua classe. Por isso, a sobrecarga precisa obrigatoriamente ser uma função livre que recebe a referência para std::ostream à esquerda e const EnsaioLaboratorial& à direita
- **operator+= (Função Membro):** O operando a esquerda é a própria instância de EnsaioUmidade, cujo estado interno é alterado diretamente com a incorporação de uma nova réplica analítica de pesagem (recalculando a média acumulada e o número de réplicas). Por alterar o objeto invocador e refletir semântica idêntica aos operadores de atribuição compostos nativos, deve ser um método membro e devolver uma referência para si mesmo (*this).

---

# Decisões de Projeto Unidade III

## 5. Por que a sua classe virou um template?
`Historico<T>` substituiu o que antes seria copiado entre o histórico de ensaios laboratoriais (HistoricoLote, guardando `std::unique_ptr<EnsaioLaboratorial>`) e outros registros cronológicos do mesmo lote, como o histórico de ocorrências de calibração/lacre (`Historico<std::string>`). Sem o template, toda a lógica de armazenamento privado sobre std::vector, proteção contra remoção/inserção retroativa e busca por chave teria de ser duplicada para cada tipo de registro do laboratório

## 6. Qual a razão de domínio de cada restrição?
- **!std::is_reference_v<T>:** o histórico de um lote precisa deter posse ou cópia própria dos seus registros para fins de auditoria, pois aceitar uma referência permitiria que o histórico apontasse para um objeto externo temporário que pode deixar de existir
- **std::is_move_constructible_v<T>:** registros laboratoriais como `std::unique_ptr<EnsaioLaboratorial>` não são copiáveis, apenas movíveis, e exigir construtibilidade por movimento garante que o contêiner interno possa realocar os registros sem falhar ou quebrar a posse única

## 7. Por que cada operação de erro tem a forma que tem?
- **`std::optional<std::size_t>` em `Historico<T>::buscarIndice`:** quem busca um lote ou ocorrência pode simplesmente receber que não há registro correspondente (std::nullopt), já que a ausência é uma resposta válida, não uma falha
- **`std::variant<double, MotivoRecusaAmostra>` em interpretarTeorUmidade:** quem valida uma entrada de amostra precisa saber o motivo exato da recusa (entrada vazia, umidade negativa, acima de 100% ou formato inválido) para orientar o operador ou escolher outro fluxo
- **Exceções (ErroParametroInvalido e ErroLoteIndisponivel, derivadas de ErroLaboratorio):** quando quem chama exige um valor válido (exigirTeorUmidade) ou um índice existente (`Historico<T>::obter`), não há valor alternativo possível a retornar, e o desenrolar da pilha interrompe o fluxo

## 8. Por que a base do CRTP não é virtual, e por que o construtor é protegido?
`ContadorInstancias<T>` não é uma interface polimórfica para ser usada por ponteiro ou referência base: ninguém manipula um ContadorInstancias*, logo não precisa de tabela virtual nem paga o custo de destrutor virtual. O construtor, o construtor de cópia, o de movimento e o destrutor são protected porque a classe só existe para ser herdada pelas classes concretas (EnsaioUmidade, EnsaioCozimento), impedindo que alguém instancie um `ContadorInstancias<T>` avulso fora de uma classe derivada

---

## O que o compilador disse

### Quebra 1: Instanciar `Historico<std::string&>` (dispara `static_assert(!std::is_reference_v<T>, ...)`)
```text
/home/borraz/LAB_QA_U2/include/LAB_QA_U2/historico_lote.hpp: In instantiation of ‘class LAB_QA_U2::Historico<std::__cxx11::basic_string<char>&>’:
/home/borraz/LAB_QA_U2/src/main.cpp:88:33:   required from here
   88 |         Historico<std::string&> historicoRefInvalido;
      |                                 ^~~~~~~~~~~~~~~~~~~~
/home/borraz/LAB_QA_U2/include/LAB_QA_U2/historico_lote.hpp:20:25: error: static assertion failed: Historico<T> nao aceita tipos por referencia: o registro do lote deve deter posse ou copia propria do dado, sem depender de referencia externa.
   20 |     static_assert(!std::is_reference_v<T>,
      |                    ~~~~~^~~~~~~~~~~~~~~~~
  • ‘!(bool)std::is_reference_v<std::__cxx11::basic_string<char>&>’ evaluates to false
```

### Quebra 2: Trocar if constexpr por if comum em `Historico<T>::descreverRegistro`
Para T = `std::unique_ptr<LAB_QA_U2::EnsaioLaboratorial>`, o ramo de std::string falha porque unique_ptr não tem .empty(), enquanto para T = std::string, o ramo de unique_ptr falha porque std::string não aceita ->:
```text
/home/borraz/LAB_QA_U2/include/LAB_QA_U2/historico_lote.hpp: In instantiation of ‘std::string LAB_QA_U2::Historico<T>::descreverRegistro(std::size_t) const [with T = std::unique_ptr<LAB_QA_U2::EnsaioLaboratorial>; std::string = std::__cxx11::basic_string<char>; std::size_t = long unsigned int]’:
/home/borraz/LAB_QA_U2/include/LAB_QA_U2/historico_lote.hpp:64:25: error: ‘const class std::unique_ptr<LAB_QA_U2::EnsaioLaboratorial>’ has no member named ‘empty’
   64 |             return item.empty() ? std::string("(ocorrencia vazia)") : item;
      |                    ~~~~~^~~~~
/home/borraz/LAB_QA_U2/include/LAB_QA_U2/historico_lote.hpp: In instantiation of ‘std::string LAB_QA_U2::Historico<T>::descreverRegistro(std::size_t) const [with T = std::__cxx11::basic_string<char>; std::string = std::__cxx11::basic_string<char>; std::size_t = long unsigned int]’:
/home/borraz/LAB_QA_U2/include/LAB_QA_U2/historico_lote.hpp:62:20: error: base operand of ‘->’ has non-pointer type ‘const std::__cxx11::basic_string<char>’
   62 |             return item->emitirRelatorioCompleto();
      |                    ^~~~
```

### Quebra 3: Acrescentar AmostraContaminada em MotivoRecusaAmostra sem tratar no switch de descrever
```text
/home/borraz/LAB_QA_U2/src/erros.cpp: In function ‘std::string_view LAB_QA_U2::descrever(MotivoRecusaAmostra)’:
/home/borraz/LAB_QA_U2/src/erros.cpp:8:12: error: enumeration value ‘AmostraContaminada’ not handled in switch [-Werror=switch]
    8 |     switch (motivo) {
      |            ^
cc1plus: all warnings being treated as errors
```

---

## Registro de Uso de LLM
- **Assistente utilizado:** Google Gemini
- **Finalidade:** Apoio na estruturação inicial das pastas e diretórios, avaliação e adaptação do tema original da Unidade I para atender aos requisitos, auxílio na criação do Makefile e CMakeLists.txt, conferência e diagnóstico de erros de compilação, além de revisão e padronização de estilo de código e documentação em Markdown
- **O que o assistente errou:** Na estruturação inicial das pastas e cabeçalhos, o assistente gerou nomes de diretórios e namespaces divergentes do nome exato do projeto (qc_macarrao e posteriormente em minúsculas lab_qa_u2, em vez do padrão do repositório LAB_QA_U2), exigindo correção manual nos caminhos de inclusão e configurações de build