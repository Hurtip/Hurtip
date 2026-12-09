# Hurtip — Library System

## 1. Visão geral

O sistema de bibliotecas do Hurtip tem como objetivo fornecer uma infraestrutura
modular, extensível e consistente para reutilização de código, tanto em Hurtip
quanto em C++.

O desenvolvimento ocorre na branch `feature/library-system`, utilizando C++17 e
uma estratégia incremental de refatoração, acompanhada de testes unitários, de
integração e de regressão.

A Hurtip já possui suporte funcional a bibliotecas nativas incorporadas ao
executável e a módulos escritos na própria linguagem. O trabalho atual
concentra-se na consolidação dessa infraestrutura, na separação de
responsabilidades e na preparação da arquitetura para futuras extensões.

A evolução do sistema deve preservar a simplicidade de utilização da linguagem,
especialmente para programadores iniciantes, sem limitar desnecessariamente as
possibilidades de expansão para programadores experientes.

## 2. Objetivos

- Separar o gerenciamento de bibliotecas da execução do interpretador.
- Suportar bibliotecas escritas em Hurtip e bibliotecas nativas escritas em C++.
- Centralizar registros de funções, aliases, namespaces e resolução de módulos.
- Estabelecer regras consistentes para conflitos entre namespaces.
- Preservar o isolamento e a persistência de estado dos módulos.
- Centralizar progressivamente o gerenciamento do ciclo de vida dos módulos.
- Preservar o comportamento existente da linguagem.
- Reduzir o acoplamento entre os componentes internos.
- Evitar a introdução prematura de complexidade arquitetural.
- Preparar uma API nativa, uma ABI versionada e um SDK para bibliotecas
  externas.
- Permitir futuramente bibliotecas híbridas e carregamento dinâmico
  multiplataforma.

## 3. Arquitetura atual

A arquitetura encontra-se em processo de reorganização. O ModuleManager já
centraliza o gerenciamento de bibliotecas nativas, aliases e namespaces de
módulos Hurtip, enquanto o interpretador ainda mantém responsabilidades
relacionadas ao ciclo de vida dos módulos.

```mermaid
flowchart TD
    I[Interpreter] --> M[ModuleManager]

    M --> R[NativeRegistry]
    M --> A[Native aliases]
    M --> N[ModuleNamespace]
    M --> FR[FunctionRegistry por modulo]

    N -->|ModuleKey| FR

    R --> F[NativeFunction]
    F --> V[RuntimeValue]

    S[Standard libraries: Math e String] -->|Registro| R

    I --> E[Environment]
    E --> V

    I --> C[Module lifecycle]
    C --> MC[Module cache]
    C --> ME[Persistent environments]
    C --> AST[Module ASTs]
    C --> LS[Loading states]
```

O diagrama representa a organização conceitual da arquitetura durante a etapa
4.3.3. Os registros de funções dos módulos estão centralizados no ModuleManager,
enquanto os demais recursos do ciclo de vida permanecem no Interpreter.

### 3.1. RuntimeValue

Arquivo: `include/hurtip/runtime/value.hpp`.

Representa os valores internos da linguagem:

- Strings.
- Números de precisão dupla.
- Booleanos.
- Arrays.

Foi separado de `Environment` para reduzir dependências e permitir sua
utilização por diferentes componentes do runtime.

O `RuntimeValue` constitui uma representação interna da linguagem e não
representa uma ABI pública para bibliotecas externas.

### 3.2. NativeFunction

Arquivo: `include/hurtip/modules/native_function.hpp`.

Define o contrato interno utilizado pelas funções nativas:

```cpp
using NativeFunction =
    std::function<RuntimeValue(const std::vector<RuntimeValue>&)>;
```

Permite que funções implementadas em C++ recebam argumentos e retornem valores
utilizando a representação interna da Hurtip.

Esse contrato é destinado à integração interna e não deve ser utilizado
diretamente como interface binária pública para plugins externos.

### 3.3. NativeRegistry

Arquivos:

- `include/hurtip/modules/native_registry.hpp`
- `src/modules/native_registry.cpp`

Responsável pelo armazenamento e pela consulta das bibliotecas nativas e de suas
respectivas funções.

Suas responsabilidades incluem:

- Registrar bibliotecas nativas.
- Armazenar funções associadas às bibliotecas.
- Verificar a existência de bibliotecas.
- Resolver funções nativas.
- Rejeitar registros inválidos ou duplicados.

O NativeRegistry não é responsável pela execução das funções registradas nem
pelo gerenciamento completo dos módulos Hurtip.

### 3.4. FunctionRegistry

Arquivo: `include/hurtip/modules/function_registry.hpp`.

Alias de tipo introduzido durante a etapa 4.2 para padronizar os registros de
funções:

```cpp
using FunctionRegistry =
    std::unordered_map<std::string, const FunctionDeclaration*>;
```

Os ponteiros são não proprietários: referenciam declarações presentes nas ASTs.
O registro não controla a vida útil dessas declarações nem encapsula, por si só,
as operações do mapa. A propriedade das ASTs dos módulos permanece no
Interpreter.

Durante a etapa 4.2, a recuperação após falhas foi ajustada para manter a AST
viva até a remoção dos registros que a referenciam.

Na etapa 4.3.3, os registros de funções foram centralizados por identidade
de módulo no ModuleManager. A propriedade das ASTs permanece no Interpreter.

O FunctionRegistry é interno e não constitui uma API pública.

### 3.5. ModuleNamespace

Arquivo: `include/hurtip/modules/module_namespace.hpp`.

Estrutura introduzida durante a etapa 4.2 para representar namespaces associados
aos módulos Hurtip.

Na etapa 4.3.3, a estrutura passou a armazenar somente a chave do módulo
(moduleKey), sem possuir uma cópia do registro de funções.

A existência de um namespace deve ser independente da quantidade de funções
declaradas pelo módulo.

Dessa forma, um módulo sem funções declaradas continua possuindo uma identidade
dentro do sistema de módulos.

Essa separação permite tratar de maneira consistente:

- Módulos que declaram funções.
- Módulos que possuem apenas instruções executáveis.
- Módulos sem funções declaradas.
- Conflitos entre aliases.
- Carregamentos repetidos.
- Diferentes aliases associados ao mesmo módulo.

A validação específica de arquivos completamente vazios poderá ser ampliada
durante a consolidação dos testes.

### 3.6. ModuleManager

Arquivos:

- `include/hurtip/modules/module_manager.hpp`
- `src/modules/module_manager.cpp`

O ModuleManager é o componente responsável pela centralização progressiva do
gerenciamento de bibliotecas e módulos da Hurtip.

Cada instância do interpretador possui seu próprio gerenciador, evitando a
utilização de singletons globais e o compartilhamento implícito de estado entre
interpretadores.

Inicialmente, o ModuleManager centralizava o acesso ao NativeRegistry. Durante a
etapa 4.2, suas responsabilidades foram ampliadas para incluir aliases nativos e
namespaces de módulos Hurtip.

#### Gerenciamento de bibliotecas nativas

| Método                  | Responsabilidade                          |
| ----------------------- | ----------------------------------------- |
| `registerNativeLibrary` | Registrar uma biblioteca nativa           |
| `hasNativeLibrary`      | Verificar a existência de uma biblioteca  |
| `findNativeFunction`    | Consultar uma função nativa               |
| `registerNativeAlias`   | Associar um alias a uma biblioteca        |
| `findNativeAlias`       | Resolver um alias nativo                  |
| `hasNativeAlias`        | Verificar a existência de um alias nativo |

O registro repetido do mesmo alias para a mesma biblioteca é aceito.

Um conflito com outra biblioteca retorna `false`. Aliases vazios e bibliotecas
inexistentes geram exceções.

#### Gerenciamento de módulos Hurtip

A etapa 4.2 amplia o ModuleManager para assumir responsabilidades relacionadas
a:

- Registro de namespaces de módulos.
- Consulta de namespaces existentes.
- Associação entre aliases e módulos.
- Organização dos registros de funções dos módulos.
- Resolução de funções por namespace.
- Tratamento de módulos sem funções declaradas.
- Identificação de conflitos entre aliases.
- Identificação de conflitos entre bibliotecas nativas e módulos Hurtip.

A integração dessas responsabilidades ao interpretador foi aplicada e validada,
incluindo conflitos entre bibliotecas nativas e módulos Hurtip nos dois
sentidos.

| Método                    | Responsabilidade                                   |
| ------------------------- | -------------------------------------------------- |
| `registerModuleNamespace` | Registrar um namespace associado a um módulo       |
| `hasModuleNamespace`      | Verificar a existência de um namespace             |
| `findModuleNamespace`     | Consultar o registro de funções do namespace       |
| `findModuleKey`           | Resolver a identidade do módulo associado ao alias |
| `removeModuleNamespace`   | Remover um namespace                               |

Na etapa 4.3.3, o ModuleManager passou a manter um único FunctionRegistry
por identidade de módulo.

Diferentes aliases associados à mesma chave consultam o mesmo registro de
funções, eliminando as cópias anteriormente mantidas pelos namespaces e
pelo Interpreter.

As regras atuais incluem:

- Preservação do registro ao adicionar outro alias ao mesmo módulo.
- Compartilhamento das funções declaradas durante a execução.
- Detecção de declarações duplicadas entre aliases do mesmo módulo.
- Isolamento dos registros entre módulos distintos.
- Preservação do registro enquanto existir um alias associado.
- Remoção do registro quando o último alias for removido.

A identificação do último alias utiliza atualmente uma busca linear nos
namespaces registrados. Essa implementação poderá ser revisada durante a
consolidação do ciclo de vida dos módulos.

#### Responsabilidades futuras

Durante a etapa 4.3, está prevista a centralização das responsabilidades
relacionadas ao ciclo de vida dos módulos:

- Cache de módulos.
- Ambientes persistentes.
- Armazenamento e vida útil das ASTs.
- Estados de carregamento.
- Recuperação após falhas.
- Gerenciamento dos recursos associados aos módulos.

### 3.7. Interpreter

Arquivos principais:

- `include/hurtip/interpreter/interpreter.hpp`
- `src/interpreter/interpreter.cpp`
- `src/interpreter/interpreter_expressions.cpp`

O Interpreter continua responsável pela execução da linguagem.

Suas responsabilidades incluem:

- Execução de instruções.
- Avaliação de expressões.
- Execução de funções Hurtip.
- Invocação de funções nativas.
- Gerenciamento do contexto de execução.
- Controle de fluxo.
- Manipulação dos ambientes de execução.
- Propagação e apresentação de erros.

A migração dos aliases nativos e dos namespaces Hurtip para o ModuleManager foi
aplicada ao código durante a etapa 4.2.

O interpretador passa a consultar o ModuleManager para operações relacionadas ao
gerenciamento e à resolução de namespaces, em vez de concentrar diretamente
todas essas responsabilidades.

Na etapa 4.3.3, o cache duplicado de registros de funções foi removido do
Interpreter. A resolução e o armazenamento desses registros passaram a
utilizar o ModuleManager.

O cache de carregamento, os ambientes persistentes dos módulos, as ASTs e os
estados de carregamento ainda permanecem sob responsabilidade do Interpreter
e serão tratados nas próximas atividades da etapa 4.3.

Na etapa 4.2, o carregamento foi reforçado para preservar a AST durante a
limpeza após falhas, restaurar o contexto por operações de troca sem alocação e
remover registros e estados de carregamento parcialmente inicializados. A
retenção da AST é realizada ao final do carregamento bem-sucedido. Essas
correções não transferem a propriedade dos recursos para o ModuleManager.

## 4. Funcionalidades disponíveis atualmente

### 4.1. Bibliotecas nativas

A Hurtip permite utilizar bibliotecas nativas implementadas em C++ e
incorporadas ao executável.

Essas bibliotecas são registradas internamente e disponibilizadas ao programador
por meio da instrução `import`.

```hurtip
import "math"
import "string"

view(math.sum(2, 3))
view(string.length("Hurtip"))
```

Também é possível definir aliases personalizados:

```hurtip
import "math" as m
import "string" as s

view(m.sqrt(25))
view(s.length("Hurtip"))
```

Atualmente, a instrução `import` consulta bibliotecas nativas previamente
registradas.

O carregamento de bibliotecas externas por nome ainda não está implementado.

### 4.2. Biblioteca padrão Math

A biblioteca Math disponibiliza operações matemáticas e científicas.

| Categoria                 | Funções                                              |
| ------------------------- | ---------------------------------------------------- |
| Operações aritméticas     | `sum`, `sub`, `mul`, `div`, `inv`                    |
| Potências e raízes        | `pow`, `sqrt`, `cbrt`                                |
| Trigonometria             | `sin`, `cos`, `tan`, `asin`, `acos`, `atan`, `atan2` |
| Funções hiperbólicas      | `sinh`, `cosh`, `tanh`, `asinh`, `acosh`, `atanh`    |
| Logaritmos e exponenciais | `log`, `log10`, `log2`, `exp`                        |
| Arredondamento            | `floor`, `ceil`, `round`, `trunc`                    |
| Operações complementares  | `abs`, `mod`, `sign`, `hypot`, `logHypot`            |
| Constantes matemáticas    | `PI`, `E`, `PHI`                                     |

Exemplo:

```hurtip
import "math" as m

view(m.sum(10, 5))
view(m.pow(2, 3))
view(m.sqrt(81))
view(m.sin(0))
```

A biblioteca possui testes relacionados à quantidade e aos tipos dos argumentos,
além de testes de comportamento matemático.

A definição de um padrão consistente para operações matemáticas inválidas e
resultados especiais deverá ser tratada separadamente da refatoração estrutural
do sistema de bibliotecas.

### 4.3. Biblioteca padrão String

A biblioteca String disponibiliza operações de manipulação, análise e conversão
de textos.

| Função      | Responsabilidade                 |
| ----------- | -------------------------------- |
| `slice`     | Extrair trechos de uma string    |
| `search`    | Buscar conteúdo em uma string    |
| `charat`    | Acessar um caractere             |
| `length`    | Obter o comprimento              |
| `reverse`   | Inverter uma string              |
| `contains`  | Verificar a presença de conteúdo |
| `isnumeric` | Verificar conteúdo numérico      |
| `tonumber`  | Converter uma string em número   |

Exemplo:

```hurtip
import "string" as s

view(s.length("Hurtip"))
view(s.reverse("Hurtip"))
view(s.contains("Hurtip", "tip"))
view(s.tonumber("123"))
```

A biblioteca possui testes relacionados a índices, intervalos, tipos de
argumentos, conversões numéricas e entradas inválidas.

### 4.4. Módulos escritos em Hurtip

A Hurtip permite carregar módulos escritos na própria linguagem por meio da
instrução `load`.

```hurtip
load "modules/greeting.hurtip" as greeting
```

O carregamento de módulos permite organizar programas em múltiplos arquivos e
reutilizar código.

Atualmente, o sistema oferece:

- Carregamento de módulos por caminho.
- Resolução de caminhos relativos ao arquivo que contém a instrução.
- Associação de aliases aos módulos.
- Chamadas de funções por namespace.
- Isolamento de variáveis entre módulos.
- Persistência de estado.
- Compartilhamento de estado entre aliases do mesmo módulo.
- Compartilhamento do registro de funções entre aliases do mesmo módulo.
- Carregamento de módulos aninhados.
- Reutilização de módulos previamente carregados.
- Detecção de dependências circulares.
- Identificação de dependências inexistentes.
- Recuperação após falhas de execução de módulos.

Exemplo de utilização:

```hurtip
load "modules/calculator.hurtip" as calc

view(calc.sum(10, 20))
```

O exemplo pressupõe que o módulo `calculator.hurtip` disponibilize uma função
denominada `sum`.

### 4.5. Aliases e namespaces

Aliases permitem atribuir nomes personalizados às bibliotecas e aos módulos.

```hurtip
import "math" as m

load "modules/calculator.hurtip" as calc
```

O namespace permite identificar a origem de uma função:

```hurtip
view(m.sum(2, 3))
view(calc.sum(10, 20))
```

A etapa 4.2 estabelece uma infraestrutura centralizada para gerenciamento desses
nomes.

O sistema deve preservar as seguintes regras:

- Um alias não deve representar simultaneamente módulos ou bibliotecas
  diferentes.
- O carregamento repetido do mesmo módulo com o mesmo alias deve ser permitido.
- Diferentes aliases podem representar o mesmo módulo.
- Aliases associados ao mesmo módulo devem compartilhar seu estado.
- Aliases associados ao mesmo módulo devem compartilhar seu registro de funções.
- Declarações duplicadas no mesmo módulo devem ser rejeitadas
  independentemente do alias utilizado.
- A existência de um namespace não deve depender da declaração de funções.
- Conflitos entre bibliotecas nativas e módulos Hurtip devem ser identificados.
- Uma falha durante o carregamento não deve impedir a reutilização posterior do
  alias.

#### Compartilhamento dos registros de funções

Na etapa 4.3.3, foi identificada uma inconsistência entre o compartilhamento
dos ambientes persistentes e o gerenciamento dos registros de funções.

Anteriormente, diferentes aliases do mesmo módulo podiam manter cópias
independentes dos registros de funções. Uma função declarada durante a
execução por meio de um alias poderia não estar disponível pelos demais.

Com a centralização, os aliases associados à mesma identidade de módulo
passaram a consultar um único registro de funções.

Essa alteração também faz com que uma declaração duplicada seja rejeitada
mesmo quando realizada por meio de aliases diferentes do mesmo módulo.

Módulos distintos continuam mantendo registros independentes.

Trata-se de uma correção semântica observável, identificada durante a
refatoração e validada por testes de integração. Programas que dependiam
do comportamento anterior poderão apresentar resultados diferentes.

### 4.6. Módulos sem funções declaradas

Um módulo não precisa declarar funções para possuir um namespace válido.

Por exemplo, o arquivo `first.hurtip` pode conter apenas:

```hurtip
view("First")
```

Esse módulo pode ser carregado normalmente:

```hurtip
load "first.hurtip" as first
```

Os testes introduzidos durante a etapa 4.2 verificam:

- Conflitos de aliases entre módulos sem funções.
- Carregamentos repetidos.
- Associação de múltiplos aliases ao mesmo módulo.

Os arquivos auxiliares utilizados nesses testes possuem instruções executáveis,
permitindo observar a execução dos módulos.

Portanto, esses testes representam módulos sem funções declaradas, e não
necessariamente arquivos completamente vazios.

### 4.7. Recuperação após falhas

O teste de integração `interpreter_module_recovery` utiliza a mesma instância do
interpretador para verificar a recuperação após falhas, incluindo a repetição de
um carregamento malsucedido e a reutilização posterior do alias por um módulo
válido.

A cobertura foi ampliada para verificar:

- Remoção de funções registradas antes da falha.
- Preservação de módulos carregados anteriormente.
- Preservação do estado de módulos válidos.
- Recuperação após falhas em módulos aninhados.
- Preservação de dependências carregadas com sucesso.

Todos os cinco cenários foram aprovados. O carregamento restaura o contexto de
execução e remove os registros do módulo malsucedido, preservando a AST durante
a limpeza dos ponteiros não proprietários.

O rollback atual não constitui uma transação completa: efeitos já produzidos,
como saídas de `view()`, não são desfeitos. A preservação de dependências
bem-sucedidas é o comportamento atual validado, não uma decisão definitiva sobre
a semântica futura.

A etapa 4.3 deverá preservar os cenários validados e revisar a propriedade dos
recursos e as responsabilidades de recuperação.

## 5. Histórico de desenvolvimento

| Commit    | Alteração                               |
| --------- | --------------------------------------- |
| `e8980f5` | Desacoplamento de RuntimeValue          |
| `0fc45bd` | Integração da branch Math               |
| `c976743` | Extração e integração de NativeRegistry |
| `c07b250` | Desacoplamento das bibliotecas padrão   |
| `0b2a775` | Introdução de ModuleManager             |
| `b2533b3` | Centralização de namespaces e recuperação de módulos |
| `97d0a82` | Integração das melhorias da biblioteca Math |
| `844f59c` | Sincronização do sistema de bibliotecas com a main |

O commit `0b2a775` inclui a correção da entrada duplicada de
`module_manager.cpp` no CMake principal.

### 5.1. Alterações concluídas — Etapa 4.2

As alterações implementadas incluem:

- Implementação do gerenciamento de aliases nativos no ModuleManager.
- Migração dos aliases nativos anteriormente armazenados no Interpreter.
- Introdução de FunctionRegistry.
- Introdução de ModuleNamespace.
- Migração do gerenciamento de namespaces Hurtip.
- Integração da resolução de funções com o ModuleManager.
- Ampliação dos testes unitários do ModuleManager.
- Introdução de testes de integração para módulos sem funções.
- Introdução de testes de conflitos entre aliases nativos e módulos Hurtip.
- Atualização da documentação do sistema de bibliotecas.

Também foram realizadas as seguintes melhorias:

- Correção sintática dos testes de conflitos entre módulos e bibliotecas
  nativas.
- Renomeação dos testes `module_empty_*` para `module_no_functions_*`.
- Ajustes na vida útil das ASTs e na ordem de confirmação do carregamento.
- Restauração do contexto de execução e limpeza dos estados em caso de falha.
- Ampliação dos testes de recuperação, incluindo dependências aninhadas.
- Validação convencional e com sanitizadores: 175/175 testes aprovados em cada
  suíte.

A implementação e a validação técnica da etapa 4.2 foram concluídas nos cenários
executados. As alterações foram registradas no commit `b2533b3`.

### 5.2. Sincronização com a main

O commit `97d0a82` integrou as melhorias da biblioteca Math ao sistema
de bibliotecas.

Posteriormente, o commit `844f59c` sincronizou a branch
`feature/library-system` com a main, preservando a arquitetura modular
e integrando as melhorias de entrada e saída, resolução de funções e
estabilidade numérica.

A suíte de referência utilizada antes da etapa 4.3.3 continha 234 testes.

### 5.3. Alterações em desenvolvimento — Etapa 4.3.3

A centralização dos registros de funções inclui:

- Armazenamento de um FunctionRegistry por identidade de módulo.
- Remoção dos registros duplicados em ModuleNamespace.
- Remoção do cache duplicado de funções no Interpreter.
- Compartilhamento dos registros entre aliases do mesmo módulo.
- Preservação do registro enquanto existir um alias associado.
- Remoção do registro após a remoção do último alias.
- Correção da inconsistência semântica entre aliases.
- Ampliação dos testes unitários do ModuleManager.
- Introdução de três testes automatizados de integração.
- Validação convencional e com sanitizadores: 237/237 testes
  aprovados em cada suíte.

A implementação foi validada em Linux. A revisão documental foi
concluída e a correção semântica foi aprovada em 9 de dezembro de 2026.

Implementação registrada no commit `55dcff1`.

A validação no Windows deverá ser realizada antes da integração
definitiva com a main.

## 6. Roteiro de implementação

### 6.1. Infraestrutura fundamental

- [x] Auditoria da arquitetura existente.
- [x] Integração da branch Math.
- [x] Extração de RuntimeValue.
- [x] Extração de NativeFunction.
- [x] Implementação de NativeRegistry.
- [x] Testes unitários de NativeRegistry.
- [x] Integração de NativeRegistry ao interpretador.
- [x] Desacoplamento das bibliotecas Math e String.

### 6.2. Etapa 4.1 — Infraestrutura e integração de ModuleManager

- [x] Criação de ModuleManager.
- [x] Centralização do acesso ao NativeRegistry.
- [x] Integração de ModuleManager ao Interpreter.
- [x] Implementação de testes unitários.
- [x] Validação da suíte de regressão.
- [x] Registro das alterações em commit.

### 6.3. Etapa 4.2 — Gerenciamento de aliases e namespaces

**Situação: concluída e registrada no commit `b2533b3`.**

- [x] Implementação dos aliases nativos no ModuleManager.
- [x] Testes isolados dos aliases nativos.
- [x] Migração dos aliases nativos no Interpreter.
- [x] Introdução de FunctionRegistry.
- [x] Introdução de ModuleNamespace.
- [x] Migração dos namespaces Hurtip.
- [x] Integração da resolução de funções.
- [x] Implementação das regras de conflitos de namespaces.
- [x] Ampliação dos testes unitários do ModuleManager.
- [x] Implementação de testes para módulos sem funções declaradas.
- [x] Validação dos testes de conflitos entre módulos sem funções.
- [x] Validação dos testes de carregamentos repetidos.
- [x] Validação dos testes de múltiplos aliases.
- [x] Validação do teste de recuperação após falhas.
- [x] Identificação da causa das falhas nos dois novos testes de conflitos.
- [x] Aplicar a correção sintática nos testes de conflitos.
- [x] Validar os conflitos entre aliases nativos e módulos Hurtip.
- [x] Renomear os testes de módulos sem funções declaradas.
- [x] Confirmar a verificação da saída dos testes de carregamento repetido.
- [x] Reforçar a recuperação e a vida útil das ASTs durante falhas.
- [x] Ampliar os testes de recuperação de módulos e dependências.
- [x] Executar a suíte completa de regressão (175/175).
- [x] Executar a suíte com ASan, UBSan e detecção de vazamentos (175/175).
- [x] Verificar a integridade do diff com `git diff --check`.
- [x] Revisar o diff completo, incluindo novos arquivos.
- [x] Confirmar a documentação atualizada no repositório.
- [x] Registrar as alterações em commit.

A cobertura específica de arquivos completamente vazios poderá ser ampliada na
etapa de consolidação, sem bloquear a etapa 4.2.

### 6.4. Etapa 4.3 — Gerenciamento do ciclo de vida dos módulos

**Situação: em desenvolvimento — etapa 4.3.3 validada em Linux.**

As correções de recuperação e vida útil realizadas na etapa 4.2 constituem uma
base para esta refatoração. A auditoria inicial identificou registros
duplicados, propriedade das ASTs no Interpreter e recuperação distribuída.

A centralização dos registros de funções foi implementada. Os demais
recursos associados ao ciclo de vida dos módulos ainda permanecem sob
responsabilidade do Interpreter.

Objetivo: centralizar progressivamente no ModuleManager o gerenciamento dos
recursos e estados associados aos módulos carregados.

A etapa deverá preservar a semântica existente da linguagem sempre que
possível, sem introduzir novas funcionalidades públicas desnecessárias.

Correções semânticas identificadas durante a refatoração deverão ser
documentadas, testadas e submetidas à revisão antes da integração.

- [x] Auditar o gerenciamento atual do ciclo de vida dos módulos.
- [x] Identificar as estruturas ainda mantidas pelo Interpreter.
- [x] Centralizar os registros de funções por identidade de módulo.
- [x] Eliminar os registros duplicados entre aliases e Interpreter.
- [ ] Definir a propriedade e a vida útil dos recursos associados aos módulos.
- [ ] Avaliar a necessidade de uma estrutura interna específica para representar
      módulos carregados.
- [ ] Centralizar o cache de módulos.
- [ ] Centralizar o gerenciamento dos ambientes persistentes.
- [ ] Centralizar o armazenamento e a vida útil das ASTs.
- [ ] Centralizar os estados de carregamento.
- [ ] Preservar a resolução de caminhos relativos.
- [ ] Preservar o isolamento entre módulos.
- [ ] Preservar o compartilhamento de estado entre aliases.
- [ ] Preservar a detecção de dependências circulares.
- [ ] Preservar a recuperação após falhas.
- [ ] Verificar a limpeza de recursos parcialmente inicializados.
- [ ] Implementar testes unitários e de integração.
- [ ] Executar a suíte completa de regressão.
- [ ] Atualizar a documentação.
- [ ] Registrar as alterações em commit.

A definição das estruturas e interfaces dessa etapa deverá ocorrer após a
auditoria do código existente, evitando abstrações prematuras.

#### Etapa 4.3.3 — Centralização dos registros de funções

- [x] Centralizar FunctionRegistry no ModuleManager.
- [x] Remover registros duplicados de ModuleNamespace.
- [x] Remover o cache duplicado de funções do Interpreter.
- [x] Validar o compartilhamento de funções entre aliases.
- [x] Validar a rejeição de declarações duplicadas.
- [x] Validar o isolamento entre módulos distintos.
- [x] Validar a preservação do registro durante a remoção de aliases.
- [x] Validar a limpeza do registro após a remoção do último alias.
- [x] Ampliar os testes unitários do ModuleManager.
- [x] Automatizar os três novos cenários de integração.
- [x] Executar a suíte convencional em Linux (237/237).
- [x] Executar a suíte com sanitizadores em Linux (237/237).
- [x] Concluir a atualização da documentação.
- [x] Aprovar a correção semântica identificada.
- [x] Registrar as alterações em commit.
- [ ] Validar a implementação no Windows.

A conclusão desta atividade não representa a conclusão integral da
etapa 4.3. A centralização dos ambientes, das ASTs, do cache de
carregamento e dos demais estados permanece pendente.

### 6.5. Etapa 4.4 — Consolidação, testes e documentação

- [ ] Revisar as responsabilidades do ModuleManager.
- [ ] Revisar as responsabilidades do Interpreter.
- [ ] Revisar as interfaces internas.
- [ ] Identificar dependências e responsabilidades duplicadas.
- [ ] Remover estruturas obsoletas.
- [ ] Revisar o tratamento de erros.
- [ ] Ampliar os testes de casos extremos.
- [ ] Verificar a consistência das regras de namespaces.
- [ ] Validar o isolamento entre instâncias do interpretador.
- [ ] Executar a suíte completa de testes.
- [ ] Consolidar a documentação arquitetural.
- [ ] Registrar as alterações em commit.

### 6.6. Resolução de bibliotecas externas

- [ ] Definir o modelo de resolução de bibliotecas por nome.
- [ ] Definir diretórios de busca.
- [ ] Definir a ordem de resolução.
- [ ] Avaliar a ampliação da instrução `import`.
- [ ] Definir regras para identificação de bibliotecas.
- [ ] Definir o tratamento de bibliotecas inexistentes.
- [ ] Avaliar mecanismos de versionamento.
- [ ] Implementar testes de resolução.

### 6.7. API nativa e ABI versionada

- [ ] Definir uma API pública para bibliotecas externas.
- [ ] Definir uma ABI C versionada.
- [ ] Definir a representação pública dos valores.
- [ ] Definir regras de propriedade e gerenciamento de memória.
- [ ] Definir o tratamento de erros entre bibliotecas e runtime.
- [ ] Definir mecanismos de registro de funções externas.
- [ ] Definir mecanismos de compatibilidade entre versões.
- [ ] Implementar uma interface C++ de conveniência.
- [ ] Documentar o contrato público.

### 6.8. SDK para desenvolvimento de bibliotecas

- [ ] Definir a estrutura do SDK.
- [ ] Disponibilizar cabeçalhos públicos.
- [ ] Disponibilizar ferramentas auxiliares de compilação.
- [ ] Disponibilizar exemplos de bibliotecas nativas.
- [ ] Documentar o processo de desenvolvimento.
- [ ] Documentar o processo de integração.
- [ ] Validar a utilização por projetos externos.

### 6.9. Carregamento dinâmico multiplataforma

- [ ] Definir uma abstração multiplataforma para carregamento dinâmico.
- [ ] Suportar bibliotecas `.so` no Linux.
- [ ] Suportar bibliotecas `.dll` no Windows.
- [ ] Suportar bibliotecas `.dylib` no macOS.
- [ ] Implementar validação de compatibilidade da ABI.
- [ ] Definir o ciclo de vida das bibliotecas carregadas.
- [ ] Definir regras de descarregamento.
- [ ] Implementar testes multiplataforma.

### 6.10. Bibliotecas externas Hurtip e bibliotecas híbridas

- [ ] Definir o formato de distribuição de bibliotecas Hurtip.
- [ ] Avaliar mecanismos de descrição e identificação de bibliotecas.
- [ ] Definir a integração entre código Hurtip e código nativo.
- [ ] Avaliar mecanismos de gerenciamento de dependências.
- [ ] Definir regras de resolução de bibliotecas híbridas.
- [ ] Implementar exemplos de integração.
- [ ] Consolidar a documentação para desenvolvedores.

As etapas posteriores à consolidação do ModuleManager representam propostas de
desenvolvimento e poderão ser revisadas conforme a evolução da linguagem.

## 7. Testes

### 7.1. Compilação e execução da suíte completa

A partir da raiz do projeto:

```bash
cmake -S . -B build -DBUILD_TESTING=ON &&
cmake --build build -j$(nproc) &&
ctest --test-dir build --output-on-failure
```

Para executar novamente os testes sem alterações no código C++:

```bash
ctest --test-dir build --output-on-failure
```

### 7.2. Teste isolado do ModuleManager

Por meio do CTest:

```bash
ctest --test-dir build --output-on-failure \
    -R '^module_manager_unit_tests$'
```

Alternativamente, por compilação direta:

```bash
mkdir -p build &&
g++ -std=c++17 -Wall -Wextra -Wpedantic -Werror \
    -Iinclude \
    src/modules/native_registry.cpp \
    src/modules/module_manager.cpp \
    tests/modules/module_manager_test.cpp \
    -o build/module_manager_tests &&
./build/module_manager_tests
```

O comando de compilação direta deverá ser revisado caso novas dependências sejam
introduzidas no ModuleManager.

### 7.3. Testes de namespaces

```bash
ctest --test-dir build --output-on-failure \
    -R '^(module_no_functions_.*|module_conflict_with_native_alias|native_alias_conflict_with_module)$'
```

Testes introduzidos durante a etapa 4.2:

| Teste                                  | Responsabilidade                                                            |
| -------------------------------------- | --------------------------------------------------------------------------- |
| `module_no_functions_alias_conflict`   | Verificar conflitos entre módulos sem funções                               |
| `module_no_functions_repeated_load`    | Verificar carregamentos repetidos                                           |
| `module_no_functions_multiple_aliases` | Verificar múltiplos aliases para um módulo                                  |
| `module_conflict_with_native_alias`    | Verificar conflito ao carregar um módulo com alias nativo existente         |
| `native_alias_conflict_with_module`    | Verificar conflito ao importar uma biblioteca com alias de módulo existente |

A nomenclatura foi revisada para distinguir módulos sem funções de arquivos
completamente vazios.

### 7.4. Teste de recuperação de módulos

```bash
ctest --test-dir build -V -R '^interpreter_module_recovery$'
```

O modo detalhado apresenta os cinco cenários internos aprovados:

```text
[PASS] Failed function removal
[PASS] Previously loaded module preservation
[PASS] Persistent module state preservation
[PASS] Nested module failure recovery
[PASS] Successful dependency preservation
Module recovery test passed.
```

Esses cenários integram um único teste registrado no CTest.

### 7.5. Testes dos componentes fundamentais

```bash
ctest --test-dir build --output-on-failure \
    -R '^(native_registry_unit_tests|standard_library_unit_tests|module_manager_unit_tests|interpreter_module_recovery)$'
```

### 7.6. Histórico de validação

| Etapa                                         | Resultado         | Tempo  |
| --------------------------------------------- | ----------------- | ------ |
| Etapa 4.1 — commit `0b2a775`                  | 170/170 aprovados | 2,95 s |
| Etapa 4.2 — validação intermediária           | 173/175 aprovados | 3,05 s |
| Etapa 4.2 — regressão convencional            | 175/175 aprovados | 2,89 s |
| Etapa 4.2 — validação final com sanitizadores | 175/175 aprovados | 5,40 s |
| Etapa 4.3 — referência antes da refatoração | 234/234 aprovados | 7,42 s |
| Etapa 4.3.3 — regressão convencional | 237/237 aprovados | 7,77 s |
| Etapa 4.3.3 — validação com sanitizadores | 237/237 aprovados | 11,14 s |

Na etapa 4.1, os 20 cenários internos do ModuleManager também foram aprovados
isoladamente após a implementação dos aliases nativos.

Os cenários internos do ModuleManager pertencem a um único teste registrado no
CTest e não devem ser somados diretamente à quantidade total de testes da suíte.

### 7.7. Validação da etapa 4.2

| Métrica            | Convencional | Com sanitizadores |
| ------------------ | -----------: | ----------------: |
| Testes registrados |          175 |               175 |
| Testes aprovados   |          175 |               175 |
| Testes com falha   |            0 |                 0 |
| Taxa de aprovação  |         100% |              100% |
| Tempo registrado   |       2,89 s |            5,40 s |

O tempo convencional corresponde à execução registrada anteriormente à última
validação combinada. A validação combinada terminou com código de saída 0.

Os cinco testes de namespaces e o teste ampliado de recuperação foram aprovados.
A inspeção do log não encontrou diagnósticos dos sanitizadores.

### 7.8. Diagnóstico das falhas identificadas

Os dois testes de conflitos entre bibliotecas nativas e módulos Hurtip
apresentaram falhas durante a análise sintática.

Mensagem apresentada:

```text
Expected a library name after 'import'
```

A investigação confirmou que os scripts utilizavam:

```hurtip
import math as shared
```

Entretanto, o parser exige que o nome da biblioteca seja representado por uma
string.

A sintaxe correta é:

```hurtip
import "math" as shared
```

#### Conflito de módulo com alias nativo

Arquivo:

`tests/modules/modules/namespaces/module_native_conflict_test.hurtip`

Conteúdo corrigido:

```hurtip
import "math" as shared
load "first.hurtip" as shared
```

Mensagem esperada:

```text
Namespace already imported: shared
```

#### Conflito de biblioteca nativa com alias de módulo

Arquivo:

`tests/modules/modules/namespaces/native_module_conflict_test.hurtip`

Conteúdo corrigido:

```hurtip
load "first.hurtip" as shared
import "math" as shared
```

Mensagem esperada:

```text
Namespace already declared: shared
```

As falhas observadas não demonstram um problema na implementação do
gerenciamento de namespaces, pois os scripts não alcançaram a etapa de execução
responsável pela identificação dos conflitos.

Após a correção, ambos os testes foram aprovados com as mensagens esperadas, e a
suíte completa passou com 175/175 testes.

### 7.9. Validação com sanitizadores

A validação foi executada em Linux com GCC 14.2.0, em uma compilação Debug
separada do diretório de build convencional:

```bash
sanitizer_build=$(mktemp -d /tmp/hurtip-sanitizers.XXXXXX)

cmake -S . -B "$sanitizer_build" \
    -DCMAKE_BUILD_TYPE=Debug \
    -DBUILD_TESTING=ON \
    -DCMAKE_CXX_FLAGS="-fsanitize=address,undefined -fno-omit-frame-pointer" \
    -DCMAKE_EXE_LINKER_FLAGS="-fsanitize=address,undefined" &&
cmake --build "$sanitizer_build" -j$(nproc) &&
ASAN_OPTIONS=detect_leaks=1:halt_on_error=1 \
UBSAN_OPTIONS=print_stacktrace=1:halt_on_error=1 \
ctest --test-dir "$sanitizer_build" --output-on-failure
```

Inspeção complementar:

```bash
grep -nEi \
    'AddressSanitizer|LeakSanitizer|UndefinedBehaviorSanitizer|runtime error:|heap-use-after-free|stack-use-after|SUMMARY:.*Sanitizer' \
    "$sanitizer_build/Testing/Temporary/LastTest.log" \
    || echo "Nenhum diagnostico de sanitizador encontrado."
```

Resultado: 175/175 testes aprovados, nenhum diagnóstico encontrado e código de
saída 0 na validação combinada. A verificação `git diff --check` também passou.

Esses resultados se limitam aos caminhos executados. Não demonstram ausência
absoluta de erros de memória, não simulam sistematicamente falhas de alocação e
não substituem a futura validação multiplataforma.

### 7.10. Validação da etapa 4.3.3

A centralização dos registros de funções foi validada em Linux,
utilizando GCC 14.2.0 e compilação Debug.

| Métrica | Convencional | Com sanitizadores |
| --- | ---: | ---: |
| Testes registrados | 237 | 237 |
| Testes aprovados | 237 | 237 |
| Testes com falha | 0 | 0 |
| Taxa de aprovação | 100% | 100% |
| Tempo registrado | 7,77 s | 11,14 s |

A compilação instrumentada utilizou ASan, UBSan e detecção de
vazamentos, com PIE desabilitado exclusivamente nessa compilação
de diagnóstico.

#### Testes de integração adicionados

| Teste | Responsabilidade |
| --- | --- |
| `module_dynamic_function_shared_aliases` | Compartilhamento de funções entre aliases |
| `module_dynamic_function_duplicate` | Rejeição de declarações duplicadas |
| `module_dynamic_function_isolation` | Isolamento entre módulos distintos |

Execução isolada:

```bash
ctest --test-dir build --output-on-failure \
    -R '^module_dynamic_function_'
```

Os três testes foram aprovados nas duas configurações.

#### Ampliação dos testes unitários

O ModuleManager recebeu três novos cenários internos:

- Compartilhamento do registro de funções entre aliases.
- Preservação do registro após a remoção de um alias.
- Limpeza do registro após a remoção do último alias.

Esses cenários integram o teste `module_manager_unit_tests`
e não aumentam individualmente a contagem do CTest.

#### Limitações da validação

- A validação no Windows permanece pendente.
- Os resultados abrangem somente os caminhos executados.
- A propriedade das ASTs e dos ambientes ainda não foi centralizada.
- Falhas de alocação não foram simuladas sistematicamente.

## 8. Estado atual das funcionalidades

| Funcionalidade                                                | Situação                |
| ------------------------------------------------------------- | ----------------------- |
| Bibliotecas nativas incorporadas ao executável                | Implementada            |
| Registro interno de bibliotecas nativas                       | Implementada            |
| Biblioteca padrão Math                                        | Implementada            |
| Biblioteca padrão String                                      | Implementada            |
| Carregamento de módulos Hurtip por caminho                    | Implementada            |
| Resolução de caminhos relativos                               | Implementada            |
| Aliases personalizados                                        | Implementada            |
| Chamadas de funções por namespace                             | Implementada            |
| Isolamento de variáveis entre módulos                         | Implementada            |
| Persistência de estado dos módulos                            | Implementada            |
| Compartilhamento de estado entre aliases                      | Implementada            |
| Carregamento de módulos aninhados                             | Implementada            |
| Reutilização de módulos carregados                            | Implementada            |
| Detecção de dependências circulares                           | Implementada            |
| Recuperação após falhas de carregamento                       | Implementada            |
| Namespaces de módulos sem funções                             | Implementada            |
| Centralização dos aliases nativos                             | Implementada            |
| Centralização dos namespaces Hurtip                           | Implementada e validada |
| Conflitos entre aliases nativos e módulos Hurtip              | Implementada e validada |
| Recuperação de falhas aninhadas e preservação de dependências | Implementada e validada |
| Centralização dos registros de funções por módulo | Implementada e validada em Linux |
| Compartilhamento de funções entre aliases | Implementada e validada em Linux |
| Detecção de declarações duplicadas entre aliases | Implementada e validada em Linux |
| Centralização do ciclo de vida dos módulos | Em desenvolvimento |
| Resolução de bibliotecas externas por nome                    | Planejada               |
| API nativa pública                                            | Planejada               |
| ABI versionada                                                | Planejada               |
| SDK para bibliotecas externas                                 | Planejado               |
| Carregamento dinâmico multiplataforma                         | Planejado               |
| Bibliotecas externas Hurtip                                   | Planejada               |
| Bibliotecas híbridas                                          | Planejada               |
| Gerenciamento de pacotes e dependências                       | Possibilidade futura    |
| Controle explícito de visibilidade e exportação               | Possibilidade futura    |

## 9. Diretrizes de desenvolvimento

- Manter alterações pequenas, revisáveis e acompanhadas de testes.
- Preservar mensagens de erro e semântica durante refatorações.
- Separar mudanças arquiteturais de alterações no comportamento público da
  linguagem.
- Evitar abstrações que não possuam uma necessidade identificada.
- Evitar a introdução prematura de complexidade.
- Manter registros internos encapsulados.
- Evitar estado global compartilhado.
- Preservar o isolamento entre instâncias do interpretador.
- Definir claramente a propriedade e a vida útil dos recursos internos.
- Garantir a recuperação consistente após falhas.
- Priorizar interfaces internas simples e bem definidas.
- Preservar a facilidade de utilização para programadores iniciantes.
- Considerar a flexibilidade necessária para programadores experientes.
- Não expor tipos internos da STL como contrato binário público para plugins
  externos.
- Utilizar futuramente uma ABI C versionada com uma interface C++ de
  conveniência.
- Validar o comportamento multiplataforma antes de considerar o sistema pronto
  para integração.
- Executar os testes unitários e de regressão antes de concluir cada etapa.
- Atualizar a documentação conforme a evolução da implementação.
- Manter o trabalho na branch `feature/library-system`.
- Não realizar push ou merge para `main` nesta fase.

## 10. Próximos passos imediatos

Antes de concluir a etapa 4.3.3:

1. Finalizar a revisão da documentação.
2. Revisar e aprovar a correção semântica dos aliases.
3. Revisar os arquivos modificados e os novos arquivos de teste.
4. Incluir no índice do Git somente os arquivos pertinentes à etapa 4.3.3.
5. Revisar o diff preparado para commit.
6. Registrar a centralização dos registros de funções em commit local.
7. Prosseguir com a centralização dos demais recursos do ciclo de vida.

A validação no Windows permanece necessária antes da integração definitiva
com a main.

A suíte convencional e a suíte com sanitizadores já foram aprovadas. Caso haja
novas alterações no código ou nos testes, repetir as validações antes do commit.

### Verificação das alterações

```bash
git diff --check &&
git diff --stat &&
git status --short
```

Listagem dos novos arquivos:

```bash
git ls-files --others --exclude-standard
```

Após a inclusão dos arquivos no índice do Git:

```bash
git diff --cached --check &&
git diff --cached --stat &&
git diff --cached
```

As próximas atividades da etapa 4.3 deverão partir de uma revisão
consolidada da centralização dos registros de funções.

A migração dos ambientes persistentes, das ASTs e dos estados de
carregamento deverá ocorrer incrementalmente, com validações independentes
e preservação dos cenários de recuperação já testados.

## 11. Documentação relacionada

- [Arquitetura](../architecture.md)
- [Módulos](../modules.md)
- [Bibliotecas nativas](../features/native-libraries.md)
- [Referência da linguagem](../language-reference.md)
- [Testes](../testing.md)

---

**Estado do desenvolvimento**

- Branch: `feature/library-system`
- Padrão C++: C++17
- Etapa atual: 4.3 — Gerenciamento do ciclo de vida dos módulos
- Atividade atual: 4.3.4 — Estrutura unificada dos módulos
- Último commit de implementação validado: `55dcff1`
- Situação: etapa 4.3.3 registrada; etapa 4.3.4 em preparação
- Última suíte convencional: 237/237 testes aprovados
- Última suíte com sanitizadores: 237/237 testes aprovados
- Auditoria do log: nenhum diagnóstico pesquisado encontrado
- Validação no Windows: pendente
- Próxima atividade: centralização progressiva dos demais recursos dos módulos

> Documento de desenvolvimento em evolução. Atualize a arquitetura, o roteiro,
> os commits e os resultados de testes conforme cada etapa for concluída.
> Funcionalidades planejadas não devem ser consideradas implementadas até que
> sua integração e validação sejam confirmadas.
