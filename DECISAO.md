# Decisões de Projeto Unidade II

## 1. Por que a base é abstrata?
`EnsaioLaboratorial` representa um ensaio qualquer, e `avaliarConformidade()`, `gerarParecerTecnico()` e `getTipoEnsaio()` são puramente virtuais porque não existe uma resposta padrão para elas: umidade tem um limite percentual, o microbiológico conta coliformes e procura Salmonella, e o cozimento olha a perda de sólidos. Se a base tivesse um corpo padrão (devolvendo `true`, por exemplo), uma classe nova que esquecesse de sobrescrever o método aprovaria lote contaminado sem ninguém perceber. Sendo puras, o compilador não deixa criar o objeto.

## 2. Por que cada herança é da forma que é?
- **Pública (`EnsaioUmidade` e `EnsaioCozimento` de `EnsaioLaboratorial`):** os dois são ensaios, então podem ser usados em qualquer lugar que espere um `EnsaioLaboratorial`.
- **Múltipla pública (`EnsaioMicrobiologico` de `EnsaioLaboratorial` e `IAuditavel`):** ele é um ensaio e também precisa ser auditável pela vigilância sanitária. Não há problema de dados duplicados porque `IAuditavel` só tem funções puras, sem atributos.
- **Privada (`HistoricoLote` de `std::vector<std::unique_ptr<EnsaioLaboratorial>>`):** o histórico usa um vector por dentro, mas não deve ser usado como um vector por quem está de fora. `insert()` e `emplace()` ficaram escondidos porque ninguém deve encaixar um ensaio no passado, e `pop_back()`, `erase()` e `clear()` porque registro de laboratório não se apaga. Expus com `using` só a consulta: `size`, `empty`, `cbegin` e `cend`.

## 3. Quem é dono de quê?
Cada ensaio tem um único dono, o `std::unique_ptr<EnsaioLaboratorial>` guardado no `std::vector` ou no `HistoricoLote`. Quando o contêiner sai de escopo, os ensaios são destruídos junto. No núcleo e no terminal não há `new` nem `delete`, só `std::make_unique` (na GUI há `new` para os widgets, ver a pergunta 11). Quem só precisa ler um ensaio recebe `const EnsaioLaboratorial&`, sem virar dono.

## 4. Por que cada operador é membro ou livre?
- **`operator<<` (livre):** o operando da esquerda é um `std::ostream`, que é da biblioteca padrão, e eu não posso acrescentar um método nele. Por isso é uma função livre que recebe o `std::ostream&` e o `const EnsaioLaboratorial&`.
- **`operator+=` (membro):** o operando da esquerda é o próprio `EnsaioUmidade`, que muda de estado: entra uma réplica nova e a média é recalculada. Devolve `*this` por referência, como o `+=` dos tipos nativos.

---

# Decisões de Projeto Unidade III

## 5. Por que a sua classe virou um template?
`Historico<T>` evita copiar a mesma classe para cada tipo de registro. Hoje ele guarda os ensaios (`HistoricoLote`, com `std::unique_ptr<EnsaioLaboratorial>`) e as ocorrências do lote, como calibração e lacre (`Historico<std::string>`). Sem o template, o armazenamento, a proteção contra remoção e a busca estariam escritos duas vezes.

## 6. Qual a razão de domínio de cada restrição?
- **`!std::is_reference_v<T>`:** o histórico precisa ser dono do que guarda. Com uma referência, o registro poderia apontar para um objeto que já deixou de existir na hora da auditoria.
- **`std::is_move_constructible_v<T>`:** `std::unique_ptr<EnsaioLaboratorial>` não é copiável, só movível, e o vector precisa mover os registros quando cresce.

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

## Unidade III — o segundo front-end

**9. O que mudou de lugar no seu código para que a GUI fosse possível?**
Pouca coisa. Desde a Unidade II as classes de ensaio já estavam na biblioteca, e desde a entrega seguinte também a validação (`interpretarTeorUmidade`, `exigirTeorUmidade`), o `descrever()`, o `Historico<T>` e as exceções. No terminal criei a classe `ApresentacaoTerminal`, que implementa `IAuditavel`, a mesma interface da janela. No núcleo mudaram duas coisas. `ensaio_laboratorial.cpp` incluía `<iostream>`, que é coisa de terminal; como o `operator<<` só precisa de `std::ostream`, agora inclui `<ostream>`. E o `interpretarTeorUmidade` usava `strtod`, que depende do locale: o `QApplication` ativa o do sistema e, em pt_BR, `12.4` era recusado como formato inválido (no terminal isso não aparecia, porque ele não chama `setlocale`). Troquei por `std::from_chars` e aproveitei para aceitar vírgula.

**10. Como se liga e desliga a GUI, e o que acontece com o `find_package` quando ela está desligada?**
A opção é `BUILD_GUI`, ligada por padrão. Com GUI: `cmake -S . -B build -DBUILD_GUI=ON && cmake --build build`. Sem GUI: `cmake -S . -B build_sem_gui -DBUILD_GUI=OFF && cmake --build build_sem_gui`. O `find_package(Qt6 ...)`, o `CMAKE_AUTOMOC` e o alvo `programa_gui` estão todos dentro do `if(BUILD_GUI)`, então com a opção desligada o Qt nem é procurado (o log do cmake não cita Qt). Conferi construindo assim.

**11. O Qt cria widgets com `new` e você não escreve `delete`. Isso contradiz o que você aprendeu sobre posse?**
Não. A árvore de objetos do Qt é outra regra de posse: widget com pai é destruído junto com o pai. Na `JanelaPrincipal`, os widgets são criados com `new` e recebem `this` como pai, e o layout de entrada passa a pertencer ao principal no `addLayout()`, então a janela é dona de tudo. Já os ensaios ficam em `unique_ptr` dentro do `HistoricoLote`, que é um atributo da janela e é o dono deles. A fronteira é o `atualizarLista()`: ele só lê cada ensaio e monta uma `QString` para o `QListWidget`, sem passar posse de nada.

**12. O Qt proíbe duas bases `QObject` em vez de resolvê-las com herança virtual. Por quê?**
Porque um `QObject` tem identidade: nome, pai, lista de filhos e conexões. Com duas bases `QObject`, o mesmo botão teria dois pais e duas listas de conexões, e "quem é o pai deste botão?" deixaria de ter uma resposta só. A herança virtual juntaria as duas cópias em uma, mas aí as duas bases dividiriam a mesma identidade, cada uma escrita como se o pai, os filhos e as conexões fossem só dela. Um objeto de interface deve ser uma coisa só, então o Qt proíbe o caso. Quando preciso de dois widgets, um contém o outro, como a janela contém o `QLabel`.

---

## O que o compilador disse — Unidade III (Qt)

### 1. Desligar o `CMAKE_AUTOMOC` no `CMakeLists.txt`
- **Etapa:** ligação (`ld`)
- **Mensagem real:**
```text
/usr/bin/ld.bfd: CMakeFiles/programa_gui.dir/src/gui/main_gui.cpp.o: na função "JanelaPrincipal::~JanelaPrincipal()":
main_gui.cpp:(.text._ZN15JanelaPrincipalD2Ev[_ZN15JanelaPrincipalD5Ev]+0xd): referência não definida para "vtable for JanelaPrincipal"
/usr/bin/ld.bfd: CMakeFiles/programa_gui.dir/src/gui/janela_principal.cpp.o: na função "JanelaPrincipal::JanelaPrincipal(QWidget*)":
janela_principal.cpp:(.text+0x6e): referência não definida para "vtable for JanelaPrincipal"
collect2: error: ld returned 1 exit status
```

### 2. Inverter a ordem das bases em `JanelaPrincipal` (`IAuditavel` antes de `QWidget`)
- **Mensagem real:**
```text
/home/borraz/LAB_QA_U2/build/programa_gui_autogen/MXUWEOXILK/moc_janela_principal.cpp:58:57: error: ‘staticMetaObject’ is not a member of ‘LAB_QA_U2::IAuditavel’
   58 |     QMetaObject::SuperData::link<LAB_QA_U2::IAuditavel::staticMetaObject>(),
      |                                                         ^~~~~~~~~~~~~~~~
```

### 3. Derivar uma classe de duas classes do Qt (`QWidget` e `QLabel`)
- **Mensagem do `moc`:**
```text
AutoMoc: /home/borraz/LAB_QA_U2/src/gui/janela_principal.hpp:13:1: warning: Class WidgetDuplo inherits from two QObject subclasses QWidget and QLabel. This is not supported!
```
- **Mensagem do compilador:**
```text
/home/borraz/LAB_QA_U2/build/programa_gui_autogen/MXUWEOXILK/moc_janela_principal.cpp:66:45: error: ‘QObject’ is an ambiguous base of ‘WidgetDuplo’
   66 |     auto *_t = static_cast<WidgetDuplo *>(_o);
      |                                             ^
```

---

## Registro de Uso de LLM
- **Assistente utilizado:** Google Gemini
- **Finalidade:** Apoio na estruturação inicial das pastas e diretórios, avaliação e adaptação do tema original da Unidade I para atender aos requisitos, auxílio na criação do Makefile e CMakeLists.txt, conferência e diagnóstico de erros de compilação, além de revisão e padronização de estilo de código e documentação em Markdown
- **O que o assistente errou:** Na estruturação inicial das pastas e cabeçalhos, o assistente gerou nomes de diretórios e namespaces divergentes do nome exato do projeto (qc_macarrao e posteriormente em minúsculas lab_qa_u2, em vez do padrão do repositório LAB_QA_U2), exigindo correção manual nos caminhos de inclusão e configurações de build

- **Assistente utilizado (Unidade III):** Google Gemini
- **Finalidade:** conferir o repositório contra o enunciado e reescreveu trechos do README e das respostas deste arquivo
- **O que o assistente errou:** o primeiro teste da janela travou, porque o diálogo modal ficou aberto e o teste não o fechava. Ao refazê-lo apareceu um bug que a verificação anterior não pegou: com o locale pt_BR do Qt, o `strtod` recusava `12.4`. A conferência inicial tinha dado a GUI como correta só porque o build passava e a janela abria. Ela também deixou passar que a GUI não usava o `variant`, que os métodos de `IAuditavel` não eram chamados na janela e que o núcleo incluía `<iostream>`
