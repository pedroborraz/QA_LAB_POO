# Sistema de Controle de Qualidade de Macarrão Acabado (LAB_QA_U2)

Este projeto implementa um sistema de controle de qualidade para um laboratório de alimentos focado em macarrão acabado, dando continuidade ao trabalho prático da Unidade I. O sistema organiza e padroniza a execução de ensaios laboratoriais essenciais para a liberação de lotes de produção, cobrindo ensaios físico-químicos (umidade), análises microbiológicas (contagem de coliformes e detecção de Salmonella) e testes tecnológicos de cocção.

A arquitetura foi desenvolvida em C++17 aplicando conceitos de orientação a objetos e programação genérica: uma classe base abstrata para o contrato comum das análises laboratoriais, uma interface pura para conformidade regulatória e auditoria, classes concretas com herança simples e herança múltipla, herança privada de um contêiner padrão em template (Historico<T>) para proteger o histórico contra alterações indevidas, contagem de instâncias por tipo via CRTP (ContadorInstancias<T>), tratamento explícito de falhas com exceções de domínio, std::optional e std::variant, além de gerenciamento de memória com std::unique_ptr (sem new ou delete manuais)

## Como compilar e rodar

```bash
make          # Configura e compila o projeto
make roda     # Compila e executa o programa de demonstração
make verifica # Executa sob o portão de avisos (-Werror) e valida a saída vivos=0
make limpa    # Remove a pasta de compilação (build/)
```

## Classes e componentes do projeto

| Classe | Papel no domínio | Forma de herança |
| :--- | :--- | :--- |
| EnsaioLaboratorial | Base abstrata para análises laboratoriais | Nenhuma (classe base abstrata) |
| IAuditavel | Interface pura para rastreabilidade e auditoria (ISO) | Nenhuma (interface pura) |
| EnsaioUmidade | Ensaio físico-químico de teor de umidade | Pública de EnsaioLaboratorial e ContadorInstancias<EnsaioUmidade> (CRTP) |
| EnsaioMicrobiologico | Ensaio microbiológico de patógenos com auditoria | Múltipla pública de EnsaioLaboratorial e IAuditavel |
| EnsaioCozimento | Ensaio tecnológico de tempo de cocção e perda de sólidos | Pública de EnsaioLaboratorial e ContadorInstancias<EnsaioCozimento> (CRTP) |
| Historico<T> / HistoricoLote | Registro cronológico e protegido de registros do lote | Privada de std::vector<T> |
| ContadorInstancias<T> | Contador genérico de instâncias vivas e criadas por tipo | Base CRTP (construtores e destrutor protegidos) |
| ErroLaboratorio | Raiz da hierarquia de exceções do domínio | Pública de std::runtime_error |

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

