# Sistema de Controle de Qualidade de Macarrão Acabado (LAB_QA_U2)

Sistema de controle de qualidade para um laboratório de macarrão, continuação do trabalho da Unidade I. Ele registra três tipos de ensaio: umidade, microbiológico (coliformes e Salmonella) e cozimento.

O código é C++17. Usa classe base abstrata, interface, herança simples e múltipla, um histórico genérico (`Historico<T>`) com herança privada de `std::vector`, contagem de instâncias com CRTP e erros tratados com exceções, `std::optional` e `std::variant`. Os objetos de domínio pertencem a `std::unique_ptr`; na GUI, os widgets pertencem à árvore de objetos do Qt.

O núcleo (`include/` e os `.cpp` de `src/`, menos o `main.cpp`) não conhece o Qt. Há dois front-ends sobre ele: o terminal (`src/main.cpp`) e a janela Qt (`src/gui/`).

## Como compilar e rodar

```bash
make          # Configura e compila o projeto
make roda     # Compila e executa o programa do terminal
make verifica # Compila, executa e confere se a última linha é vivos=0
make limpa    # Remove a pasta de compilação (build/)
```

`BUILD_GUI` vem ligada por padrão e precisa do Qt 6 Widgets. Para escolher:

```bash
# Com GUI
cmake -S . -B build -DBUILD_GUI=ON
cmake --build build

# Sem GUI; o Qt não é procurado
cmake -S . -B build_sem_gui -DBUILD_GUI=OFF
cmake --build build_sem_gui
```

Com a GUI ligada saem dois executáveis, `programa_demonstracao` (terminal) e `programa_gui`. Desligada, sai só o do terminal. Para abrir a janela: `./build/programa_gui`.

## Classes e componentes do projeto

| Classe | Papel | Herança |
| :--- | :--- | :--- |
| EnsaioLaboratorial | Base abstrata para análises laboratoriais | Nenhuma (classe base abstrata) |
| IAuditavel | Interface pura de rastreabilidade e auditoria | Implementada por EnsaioMicrobiologico, ApresentacaoTerminal e JanelaPrincipal |
| EnsaioUmidade | Ensaio físico-químico de teor de umidade | Pública de EnsaioLaboratorial e ContadorInstancias<EnsaioUmidade> (CRTP) |
| EnsaioMicrobiologico | Ensaio microbiológico de patógenos com auditoria | Múltipla pública de EnsaioLaboratorial e IAuditavel |
| EnsaioCozimento | Ensaio tecnológico de tempo de cocção e perda de sólidos | Pública de EnsaioLaboratorial e ContadorInstancias<EnsaioCozimento> (CRTP) |
| Historico<T> / HistoricoLote | Registros do lote em ordem, sem remoção | Privada de std::vector<T> |
| ContadorInstancias<T> | Contador genérico de instâncias vivas e criadas por tipo | Base CRTP (construtores e destrutor protegidos) |
| ErroLaboratorio | Raiz da hierarquia de exceções do domínio | Pública de std::runtime_error |
| ApresentacaoTerminal | Implementa IAuditavel no terminal | Pública de IAuditavel |
| JanelaPrincipal | Janela Qt | Pública de QWidget e IAuditavel, nessa ordem |

## Saída de make roda

```text
=== 1. o acervo polimorfico ===
  [Ensaio Fisico-Quimico de Umidade] Lote: LT-MAC-2026-01 | Responsavel: Dra. Ana Silva (CRQ 1234) | Situacao: CONFORME | Detalhes: Teor de umidade medido em 12.40% (limite max: 13.00% | replicas: 1)
  [Ensaio Microbiologico] Lote: LT-MAC-2026-01 | Responsavel: Dr. Bruno Castro (CRBio 5678) | Situacao: CONFORME | Detalhes: Coliformes a 45C: 4 UFC/g | Salmonella: AUSENTE em 25g
  [Ensaio Tecnologico de Cozimento] Lote: LT-MAC-2026-01 | Responsavel: Eng. Carlos Lima (CREA 9101) | Situacao: CONFORME | Detalhes: Tempo ideal de coccao: 8.5 min | Perda de solidos em agua: 4.8% (tolerancia: <= 6.0%)

=== 2. os operadores ===
  Antes da replica:  [Ensaio Fisico-Quimico de Umidade] Lote: LT-MAC-2026-02 | Responsavel: Dra. Ana Silva | Situacao: NAO CONFORME | Detalhes: Teor de umidade medido em 13.20% (limite max: 13.00% | replicas: 1)
  Apos replica (+=): [Ensaio Fisico-Quimico de Umidade] Lote: LT-MAC-2026-02 | Responsavel: Dra. Ana Silva | Situacao: CONFORME | Detalhes: Teor de umidade medido em 12.50% (limite max: 13.00% | replicas: 2)

=== 3. os contadores ===
  dentro do escopo: ... vivos=3 criados=5
  depois do escopo: ... vivos=0

=== 4. os templates ===
  HistoricoLote[0]: [Ensaio Fisico-Quimico de Umidade] Lote: LT-MAC-2026-03 | Responsavel: Dra. Ana Silva | Situacao: CONFORME | Detalhes: Teor de umidade medido em 12.00% (limite max: 13.00% | replicas: 1)
  Historico<string>[0]: Calibracao da estufa conferida antes da batelada
  Terminal: 2 ensaios
  ISO_17025: ATENDIDA
  CRTP EnsaioUmidade   -> vivos=1 criados=6
  CRTP EnsaioCozimento -> vivos=1 criados=2

=== 5. os erros ===
  interpretar('12.4') -> valido: 12.4%
  interpretar('') -> recusado: entrada vazia para o teor de umidade
  interpretar('-2.5') -> recusado: teor de umidade negativo e fisicamente impossivel
  interpretar('115.0') -> recusado: teor de umidade acima de 100% e fisicamente impossivel
  buscarIndice('LT-99'): nullopt
  par('-5.0') interpretar -> teor de umidade negativo e fisicamente impossivel
  par('-5.0') exigir      -> excecao: Parametro invalido (teor de umidade negativo e fisicamente impossivel): '-5.0'
vivos=0
```

