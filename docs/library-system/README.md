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

A arquitetura do sistema de bibliotecas utiliza uma separação entre a execução
da linguagem e o gerenciamento do ciclo de vida dos módulos.

O Interpreter permanece responsável pela execução das instruções, avaliação
das expressões e gerenciamento do contexto de execução.

O ModuleManager centraliza os registros de bibliotecas nativas, aliases,
namespaces e recursos associados aos módulos escritos em Hurtip.

Cada módulo possui uma identidade baseada em seu caminho resolvido e um
ModuleRecord que reúne seu registro de funções, ambiente persistente, AST
e estado de carregamento.

```mermaid
flowchart TD
    I[Interpreter] --> M[ModuleManager]

    M --> R[NativeRegistry]
    M --> A[Native aliases]
    M --> N[ModuleNamespace]
    M --> MR[ModuleRecord]

    N -->|ModuleKey| MR

    MR --> FR[FunctionRegistry]
    MR --> ME[Persistent Environment]
    MR --> AST[Module AST]
    MR --> MS[ModuleState]

    FR -.->|Non-owning references| AST

    MS --> L[Loading]
    MS --> LD[Loaded]

    R --> F[NativeFunction]
    F --> V[RuntimeValue]

    S[Standard libraries] -->|Registration| R

    I --> E[Execution Environment]
    E --> V
    ME --> V
```

O diagrama representa a organização conceitual da arquitetura após a
consolidação da etapa 4.3.4. Diferentes aliases associados à mesma identidade
de módulo compartilham os recursos armazenados no mesmo ModuleRecord.

O gerenciamento do ciclo de vida dos módulos está centralizado no
ModuleManager, enquanto o Interpreter coordena o carregamento, a execução,
a restauração do contexto e a propagação de erros.

Essa arquitetura constitui uma base interna para a evolução do sistema de
bibliotecas. O carregamento dinâmico de bibliotecas nativas externas e a
definição de uma ABI pública ainda não foram implementados.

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
O registro não controla a vida útil dessas declarações.

Na etapa 4.3.3, os registros de funções dos módulos foram centralizados por
identidade no ModuleManager.

Na etapa 4.3.4, cada registro passou a integrar um ModuleRecord, juntamente
com a AST, o ambiente persistente e o estado de carregamento do módulo.

A ordem de destruição dos membros do ModuleRecord garante que o registro
de funções seja destruído antes da AST que contém as declarações referenciadas.

O registro de funções globais permanece sob responsabilidade do Interpreter.

O FunctionRegistry é interno e não constitui uma API pública.

### 3.5. ModuleNamespace

Arquivo: `include/hurtip/modules/module_namespace.hpp`.

Representa a associação entre um alias e a identidade de um módulo Hurtip.

```cpp
struct ModuleNamespace
{
    std::string moduleKey;
};
```

A estrutura não possui registros de funções, ambientes persistentes,
ASTs ou estados de carregamento próprios.

Esses recursos pertencem ao ModuleRecord identificado pela chave do módulo.

Diferentes aliases associados à mesma chave compartilham:

- O registro de funções.
- O ambiente persistente.
- A AST do módulo.
- O estado de carregamento.

A existência de um namespace permanece independente da quantidade de funções
declaradas pelo módulo.

Essa separação permite tratar módulos sem funções, carregamentos repetidos,
conflitos entre aliases e diferentes aliases associados ao mesmo módulo.

A validação específica de arquivos completamente vazios poderá ser ampliada
durante a consolidação dos testes.

#### 3.5.1. ModuleRecord

Arquivo: `include/hurtip/modules/module_record.hpp`.

Introduzido durante a etapa 4.3.4 para unificar os recursos associados
a uma identidade de módulo.

```cpp
enum class ModuleState
{
    Loading,
    Loaded
};

struct ModuleRecord
{
    std::unique_ptr<std::vector<std::unique_ptr<ASTNode>>> statements;

    std::shared_ptr<Environment> environment;

    FunctionRegistry functions;

    ModuleState state = ModuleState::Loading;
};
```

O ModuleManager mantém um ModuleRecord por chave de módulo.

| Membro | Responsabilidade |
| ------ | ---------------- |
| `statements` | Propriedade exclusiva da AST do módulo |
| `environment` | Referência compartilhada ao ambiente persistente |
| `functions` | Registro de referências não proprietárias às funções |
| `state` | Estado de carregamento do módulo |

##### Propriedade e vida útil

A AST permanece armazenada no ModuleRecord durante a vida útil do
registro do módulo.

O ambiente utiliza propriedade compartilhada, permitindo sua utilização
pelo Interpreter durante a execução.

O FunctionRegistry não possui as declarações de funções que referencia.

A ordem de declaração dos membros foi estabelecida para que o registro
de funções seja destruído antes da AST.

##### Estados de carregamento

- `Loading`: módulo registrado, ainda em processo de inicialização.
- `Loaded`: módulo inicializado e carregado com sucesso.

A ausência de um ModuleRecord representa um módulo não registrado.

A transição para Loaded exige que o ambiente persistente e a AST
estejam inicializados.

Uma AST vazia e um registro sem funções são permitidos pelo modelo
de armazenamento.

Em caso de falha durante o carregamento, o registro incompleto e seus
aliases são removidos pelo ModuleManager.

Módulos carregados com sucesso não são removidos pela operação de rollback.

Não existe atualmente um estado Failed persistente. A remoção do registro
incompleto permite uma nova tentativa de carregamento da mesma identidade.

O ModuleRecord constitui uma estrutura interna do runtime e não representa
uma API ou ABI pública para bibliotecas externas.

### 3.6. ModuleManager

Arquivos:

- `include/hurtip/modules/module_manager.hpp`
- `src/modules/module_manager.cpp`

O ModuleManager é o componente responsável pelo gerenciamento
centralizado de bibliotecas e módulos da Hurtip.

Cada instância do interpretador possui seu próprio gerenciador, evitando a
utilização de singletons globais e o compartilhamento implícito de estado entre
interpretadores.

Inicialmente, o ModuleManager centralizava o acesso ao NativeRegistry. Durante a
etapa 4.2, suas responsabilidades foram ampliadas para incluir aliases nativos e
namespaces de módulos Hurtip.

Nas etapas 4.3.3 e 4.3.4, foram centralizados os registros de funções,
os ambientes persistentes, a propriedade das ASTs, os estados de
carregamento e a recuperação de módulos incompletos.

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

O ModuleManager centraliza os namespaces e os recursos associados
aos módulos escritos em Hurtip.

A etapa 4.3.4 consolidou o armazenamento desses recursos em um
ModuleRecord por identidade de módulo.

| Método | Responsabilidade |
| ------ | ---------------- |
| `registerModuleNamespace` | Registrar um alias associado a um módulo |
| `hasModuleNamespace` | Verificar a existência de um namespace |
| `findModuleNamespace` | Consultar o registro de funções |
| `findModuleKey` | Resolver a identidade associada ao alias |
| `setModuleEnvironment` | Registrar o ambiente persistente |
| `findModuleEnvironment` | Consultar o ambiente persistente |
| `setModuleStatements` | Transferir a propriedade da AST |
| `findModuleStatements` | Consultar a AST do módulo |
| `findModuleState` | Consultar o estado de carregamento |
| `markModuleLoaded` | Finalizar o carregamento |
| `rollbackModuleLoad` | Remover um módulo incompleto e seus aliases |
| `removeModuleNamespace` | Remover um alias associado ao módulo |

##### Identidade e compartilhamento

Diferentes aliases associados à mesma chave utilizam o mesmo
ModuleRecord.

As regras atuais incluem:

- Compartilhamento do registro de funções entre aliases.
- Compartilhamento do ambiente persistente.
- Compartilhamento da AST e do estado de carregamento.
- Preservação dos recursos ao adicionar novos aliases.
- Detecção de declarações duplicadas no mesmo módulo.
- Isolamento dos registros entre módulos distintos.
- Detecção de conflitos entre aliases nativos e módulos Hurtip.

##### Inicialização dos recursos

O registro de uma nova identidade cria um ModuleRecord no estado Loading.

O ambiente persistente e a AST são registrados separadamente.

As operações de inicialização rejeitam módulos inexistentes,
recursos nulos e tentativas de substituir recursos já inicializados.

O ambiente utiliza propriedade compartilhada.

A AST utiliza propriedade exclusiva, transferida por meio
de std::unique_ptr.

A operação setModuleStatements recebe o std::unique_ptr por valor.
A propriedade é transferida para a operação mesmo quando o
registro é rejeitado. Nesse caso, o recurso recebido é destruído.

A operação findModuleStatements retorna um ponteiro não proprietário
para o vetor de declarações da AST, ou nullptr quando indisponível.

Sua validade depende da permanência do recurso no ModuleRecord.
A consulta não transfere a propriedade da AST.

##### Estados de carregamento

A operação findModuleState retorna std::nullopt quando a identidade
não está registrada.

A operação markModuleLoaded permite a transição de Loading para Loaded
somente quando o ambiente e a AST estão inicializados.

Identidades inexistentes, registros incompletos e módulos que já
estão no estado Loaded são rejeitados nessa operação.

##### Recuperação após falhas

A operação rollbackModuleLoad remove exclusivamente registros
no estado Loading.

Quando executada com sucesso:

- Remove todos os aliases associados ao módulo incompleto.
- Remove o ModuleRecord correspondente.
- Destrói o registro de funções e a AST.
- Libera a propriedade do gerenciador sobre o ambiente persistente.
- Preserva os demais módulos e seus recursos.
- Permite uma nova tentativa de carregamento da mesma identidade.

A operação retorna false quando o módulo não existe ou já está
no estado Loaded.

O contrato noexcept estabelece que nenhuma exceção deve escapar
da operação de rollback.

O rollback não representa uma transação global e não desfaz
automaticamente todos os efeitos produzidos durante a execução.

Dependências carregadas com sucesso permanecem registradas.

##### Remoção de namespaces

A operação removeModuleNamespace permanece disponível para remover
um alias individual.

Enquanto existirem outros aliases associados à mesma identidade,
o ModuleRecord e seus recursos são preservados.

Quando o último alias é removido, o registro correspondente também
é removido.

Essa operação é distinta do rollback de carregamento e não é mais
utilizada pelo Interpreter para recuperar módulos incompletos.

A identificação do último alias e a remoção dos aliases durante
o rollback utilizam buscas lineares nos namespaces registrados.

#### Responsabilidades futuras

A centralização dos recursos internos estabelece uma base para
as próximas etapas do sistema de bibliotecas.

Entre as responsabilidades ainda planejadas estão:

- Resolução de bibliotecas externas.
- Integração com mecanismos de carregamento dinâmico.
- Gerenciamento do ciclo de vida de bibliotecas nativas externas.
- Integração com uma API nativa e uma ABI versionada.
- Suporte a bibliotecas híbridas.

Essas funcionalidades ainda não fazem parte da implementação atual.

### 3.7. Interpreter

Arquivos principais:

- `include/hurtip/interpreter/interpreter.hpp`
- `src/interpreter/interpreter.cpp`
- `src/interpreter/interpreter_expressions.cpp`

O Interpreter permanece responsável pela execução da linguagem.

Suas responsabilidades incluem:

- Execução de instruções.
- Avaliação de expressões.
- Execução de funções Hurtip.
- Invocação de funções nativas.
- Controle de fluxo.
- Gerenciamento dos ambientes de execução.
- Armazenamento do registro de funções globais.
- Gerenciamento do contexto de execução.
- Coordenação do carregamento de módulos.
- Propagação de erros.

#### Integração com o ModuleManager

Cada Interpreter possui sua própria instância do ModuleManager.

O gerenciamento dos aliases, registros de funções dos módulos,
ambientes persistentes, ASTs e estados de carregamento está
centralizado no ModuleManager.

O Interpreter consulta e utiliza esses recursos durante a execução,
sem manter estruturas paralelas para seu armazenamento.

#### Contexto de execução

O Interpreter mantém as informações necessárias para identificar
o contexto de execução atual:

- Caminho do arquivo em execução.
- Namespace atual.
- Ambiente de execução atual.

O ambiente global e o registro de funções globais permanecem
sob responsabilidade do Interpreter.

Durante o carregamento de um módulo, o contexto anterior é
preservado para permitir sua restauração após a execução.

#### Coordenação do carregamento

O Interpreter coordena as seguintes operações:

1. Resolver o caminho e a identidade do módulo.
2. Verificar conflitos entre aliases e namespaces.
3. Consultar o estado de carregamento no ModuleManager.
4. Reutilizar módulos carregados com sucesso.
5. Detectar dependências circulares.
6. Ler o conteúdo do arquivo.
7. Registrar uma nova identidade de módulo.
8. Inicializar o ambiente persistente.
9. Executar a análise léxica e sintática.
10. Transferir a propriedade da AST ao ModuleManager.
11. Executar as instruções no contexto do módulo.
12. Restaurar o contexto anterior.
13. Finalizar o carregamento por meio de markModuleLoaded.

A AST é transferida ao ModuleManager antes da execução das
instruções, preservando a vida útil das declarações de funções.

#### Tratamento de falhas

Caso ocorra uma exceção durante a inicialização ou execução
do módulo, o Interpreter restaura o contexto anterior.

A restauração utiliza operações de troca sem novas alocações
explícitas e pode ser chamada repetidamente sem alterar
novamente o contexto restaurado.

Quando o Interpreter iniciou o registro do módulo, a operação
rollbackModuleLoad é utilizada para remover o registro incompleto
e seus aliases.

Após a limpeza, a exceção original é propagada.

Módulos previamente carregados e dependências inicializadas
com sucesso são preservados.

Essa separação permite que o Interpreter coordene a execução
sem assumir diretamente a propriedade dos recursos persistentes
dos módulos.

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

A recuperação após falhas foi inicialmente implementada durante a
etapa 4.2 e consolidada durante a etapa 4.3.4.

O Interpreter coordena a restauração do contexto de execução,
enquanto o ModuleManager centraliza a remoção dos recursos
associados ao módulo incompleto.

#### Processo de recuperação

Quando ocorre uma falha após o registro de um novo módulo:

1. O Interpreter restaura o contexto de execução anterior.
2. O ModuleManager verifica o estado do módulo.
3. Os aliases associados ao módulo incompleto são removidos.
4. O ModuleRecord correspondente é removido.
5. Os recursos pertencentes ao registro são liberados.
6. A exceção original é propagada pelo Interpreter.

A restauração do contexto ocorre antes da remoção dos recursos
do módulo.

A operação rollbackModuleLoad possui contrato noexcept e atua
exclusivamente sobre módulos no estado Loading.

Módulos no estado Loaded são protegidos contra essa operação.

#### Comportamentos validados

O teste de integração interpreter_module_recovery utiliza a
mesma instância do Interpreter para verificar a recuperação
e a continuidade da execução após falhas.

A cobertura atual inclui:

- Remoção de funções registradas antes da falha.
- Repetição de carregamentos malsucedidos.
- Reutilização de aliases após falhas.
- Preservação de módulos carregados anteriormente.
- Preservação do estado de módulos válidos.
- Recuperação após falhas em módulos aninhados.
- Preservação de dependências carregadas com sucesso.
- Remoção de funções declaradas dinamicamente antes da falha.
- Recarregamento do mesmo módulo após a correção do arquivo.
- Recuperação após erros léxicos.
- Recuperação após erros sintáticos.
- Recuperação após dependências circulares.

Os dez cenários internos do teste de integração foram aprovados.

Os testes unitários do ModuleManager também verificam a remoção
dos registros incompletos, a limpeza de múltiplos aliases,
a liberação dos recursos, a proteção de módulos carregados
e a possibilidade de registrar novamente a mesma identidade.

#### Limitações atuais

O rollback não constitui uma transação global.

Efeitos produzidos antes da falha, como saídas de view(),
não são automaticamente desfeitos.

A operação também não desfaz automaticamente alterações
realizadas em outros módulos ou aliases de bibliotecas nativas.

Dependências carregadas com sucesso permanecem registradas.
Esse comportamento foi preservado e validado durante a
refatoração, podendo ser reavaliado em futuras decisões
sobre a semântica de carregamento.

Não existe um estado Failed persistente. A remoção do registro
incompleto permite uma nova tentativa de carregamento.

O contrato noexcept não constitui uma garantia de recuperação
diante de qualquer falha do processo. Falhas de alocação ainda
não foram submetidas a testes sistemáticos de injeção de falhas.

A validação desta etapa foi realizada em Linux, incluindo
execuções com AddressSanitizer, UndefinedBehaviorSanitizer
e detecção de vazamentos habilitada.

A validação no Windows permanece pendente.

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
| `55dcff1` | Centralização dos registros de funções |
| `4aeeb6d` | Registro documental da etapa 4.3.3 |
| `09997ef` | Introdução de ModuleRecord e centralização dos recursos |
| `26ab916` | Centralização dos ambientes persistentes |
| `dd76c71` | Centralização da propriedade das ASTs |
| `c9cbd1f` | Centralização dos estados de carregamento |
| `550918b` | Centralização do rollback de módulos |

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

### 5.3. Alterações concluídas — Etapa 4.3.3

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

### 5.4. Alterações concluídas — Etapa 4.3.4

A etapa 4.3.4 consolidou a propriedade dos recursos e o gerenciamento
do ciclo de vida dos módulos Hurtip.

As alterações foram implementadas incrementalmente, preservando
pontos de recuperação entre os marcos de desenvolvimento.

#### Estrutura unificada dos módulos

Commit: `09997ef`.

- Introdução de ModuleRecord.
- Armazenamento dos registros por identidade de módulo.
- Migração dos registros de funções para ModuleRecord.
- Preservação do compartilhamento de recursos entre aliases.

#### Ambientes persistentes

Commit: `26ab916`.

- Migração dos ambientes persistentes para ModuleRecord.
- Centralização das operações de inicialização e consulta.
- Remoção do armazenamento paralelo no Interpreter.
- Ampliação dos testes de propriedade e compartilhamento.

#### Propriedade das ASTs

Commit: `dd76c71`.

- Transferência da propriedade das ASTs para ModuleRecord.
- Preservação da vida útil das declarações de funções.
- Transferência da AST antes da execução do módulo.
- Remoção do armazenamento paralelo de ASTs no Interpreter.
- Ampliação dos testes de propriedade, destruição e recuperação.

#### Estados de carregamento

Commit: `c9cbd1f`.

- Introdução dos estados Loading e Loaded.
- Centralização das consultas e transições de estado.
- Validação dos recursos necessários para finalizar o carregamento.
- Remoção das estruturas paralelas de controle de carregamento.
- Preservação da detecção de dependências circulares.

#### Recuperação após falhas

Commit: `550918b`.

- Introdução da operação rollbackModuleLoad.
- Estabelecimento do contrato noexcept para o rollback.
- Remoção dos aliases e recursos de módulos incompletos.
- Proteção dos módulos carregados com sucesso.
- Restauração do contexto antes da liberação dos recursos.
- Preservação das dependências carregadas com sucesso.
- Ampliação dos testes de recuperação após falhas léxicas,
  sintáticas, de execução e dependências circulares.

#### Validação da etapa 4.3.4

A implementação foi concluída em 9 de dezembro de 2026.

A validação final em Linux apresentou os seguintes resultados:

| Validação | Resultado |
| --------- | --------- |
| Suíte completa em Debug | 237/237 testes aprovados |
| Suíte completa com ASan e UBSan | 237/237 testes aprovados |
| Cenários internos do ModuleManager | 78 cenários aprovados |
| Cenários internos de recuperação | 10 cenários aprovados |

A execução com sanitizadores utilizou detecção de vazamentos
habilitada.

Os cenários internos integram os respectivos executáveis de
teste e não representam testes adicionais aos 237 registrados
na suíte do CTest.

A implementação da etapa 4.3.4 foi concluída e registrada
nos respectivos commits.

A validação no Windows e a integração definitiva com a main
permanecem pendentes.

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

**Situação: implementação concluída e validada em Linux.**

As correções de recuperação e vida útil realizadas na etapa 4.2
constituíram a base para esta refatoração.

A auditoria inicial identificou registros duplicados, propriedade
das ASTs no Interpreter e responsabilidades distribuídas de
gerenciamento e recuperação dos módulos.

A etapa 4.3 centralizou os recursos e estados associados aos módulos
no ModuleManager, utilizando ModuleRecord como estrutura interna
de armazenamento por identidade.

A refatoração preservou os comportamentos existentes sempre que
possível. A inconsistência semântica identificada no compartilhamento
de funções entre aliases foi documentada, testada e aprovada.

#### Objetivos gerais

- [x] Auditar o gerenciamento do ciclo de vida dos módulos.
- [x] Identificar as estruturas mantidas pelo Interpreter.
- [x] Centralizar os registros de funções por identidade de módulo.
- [x] Eliminar os registros duplicados entre aliases e Interpreter.
- [x] Definir a propriedade e a vida útil dos recursos.
- [x] Avaliar e introduzir uma estrutura interna unificada.
- [x] Centralizar o cache de módulos.
- [x] Centralizar os ambientes persistentes.
- [x] Centralizar o armazenamento e a vida útil das ASTs.
- [x] Centralizar os estados de carregamento.
- [x] Preservar a resolução de caminhos relativos.
- [x] Preservar o isolamento entre módulos.
- [x] Preservar o compartilhamento de estado entre aliases.
- [x] Preservar a detecção de dependências circulares.
- [x] Preservar a recuperação após falhas.
- [x] Verificar a limpeza de recursos parcialmente inicializados
      nos cenários testados.
- [x] Implementar testes unitários e de integração.
- [x] Executar a suíte completa de regressão em Linux.
- [x] Registrar as alterações de implementação em commits.
- [x] Concluir a revisão e o registro documental na etapa 4.4.
- [ ] Validar a implementação no Windows durante a etapa 4.4.

#### Etapa 4.3.3 — Centralização dos registros de funções

Commit de implementação: `55dcff1`.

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
- [x] Concluir a atualização da documentação desta atividade.
- [x] Aprovar a correção semântica identificada.
- [x] Registrar as alterações em commit.

#### Etapa 4.3.4 — Estrutura unificada dos módulos

- [x] 4.3.4.1 — Auditar as estruturas e responsabilidades existentes.
- [x] 4.3.4.2 — Definir e aprovar a arquitetura conceitual.
- [x] 4.3.4.3 — Definir os contratos de propriedade e vida útil.
- [x] 4.3.4.4 — Introduzir ModuleRecord.
- [x] 4.3.4.5 — Migrar os registros de funções.
- [x] 4.3.4.6 — Migrar os ambientes persistentes.
- [x] 4.3.4.7 — Migrar a propriedade das ASTs.
- [x] 4.3.4.8 — Centralizar os estados de carregamento.
- [x] 4.3.4.9 — Centralizar a recuperação após falhas.

| Marco | Commit |
| ----- | ------ |
| ModuleRecord e registros de funções | `09997ef` |
| Ambientes persistentes | `26ab916` |
| Propriedade das ASTs | `dd76c71` |
| Estados de carregamento | `c9cbd1f` |
| Recuperação após falhas | `550918b` |

A implementação da etapa 4.3.4 foi concluída em 9 de dezembro
de 2026.

A validação final em Linux aprovou 237/237 testes na suíte
convencional e 237/237 testes na suíte com sanitizadores,
com detecção de vazamentos habilitada.

A conclusão da implementação da etapa 4.3 estabelece a base
para a etapa 4.4, responsável pela consolidação documental,
validação multiplataforma e preparação da integração com a main.

A resolução de bibliotecas externas, a API nativa pública,
a ABI versionada e o carregamento dinâmico permanecem fora
do escopo desta etapa.

### 6.5. Etapa 4.4 — Consolidação, testes e documentação

**Situação: em desenvolvimento — consolidação da arquitetura interna.**

A etapa 4.4 tem como objetivo consolidar as alterações implementadas
durante a etapa 4.3, revisar os contratos internos, registrar as
decisões arquiteturais e preparar a integração com a main.

Esta etapa não introduz novas funcionalidades públicas relacionadas
ao carregamento de bibliotecas externas.

#### Atividades de consolidação

- [x] 4.4.1 — Levantamento da documentação existente.
- [x] 4.4.2 — Auditoria da arquitetura e das responsabilidades.
- [x] 4.4.3 — Atualização da documentação técnica.
- [x] 4.4.4 — Atualização do roadmap.
- [x] 4.4.5 — Registro das decisões e limitações.
- [x] 4.4.6 — Validação e registro da documentação em commit.
- [ ] 4.4.7 — Preparação da validação multiplataforma.
- [ ] 4.4.8 — Preparação da integração com a main.

#### Revisão arquitetural

- [x] Revisar as responsabilidades do ModuleManager.
- [x] Revisar as responsabilidades do Interpreter.
- [x] Revisar as interfaces internas relacionadas ao ciclo de vida.
- [x] Identificar dependências e responsabilidades duplicadas.
- [x] Confirmar a remoção das antigas estruturas de armazenamento
      dos módulos no Interpreter.
- [x] Revisar o tratamento de erros durante o carregamento.
- [x] Documentar a propriedade e a vida útil dos recursos.
- [x] Documentar os contratos de recuperação após falhas.

#### Validação técnica

- [x] Ampliar os testes de casos extremos durante a etapa 4.3.4.
- [x] Validar as regras de namespaces nos cenários automatizados.
- [x] Validar o compartilhamento de recursos entre aliases.
- [x] Validar o isolamento entre módulos distintos.
- [x] Validar a recuperação após falhas de carregamento.
- [x] Executar a suíte completa em Linux (237/237).
- [x] Executar a suíte com ASan e UBSan em Linux (237/237).
- [x] Executar a validação com detecção de vazamentos habilitada.
- [ ] Confirmar a cobertura do isolamento entre instâncias
      independentes do Interpreter.
- [ ] Validar a implementação no Windows.
- [ ] Executar novamente os testes após a sincronização
      com a versão atual da main.

#### Consolidação documental

- [x] Atualizar a representação da arquitetura.
- [x] Documentar ModuleRecord e ModuleState.
- [x] Atualizar as responsabilidades do ModuleManager.
- [x] Atualizar as responsabilidades do Interpreter.
- [x] Documentar o processo de recuperação após falhas.
- [x] Registrar os marcos de implementação da etapa 4.3.4.
- [x] Consolidar o registro das validações realizadas.
- [x] Registrar as decisões arquiteturais e limitações.
- [x] Revisar a consistência geral da documentação.
- [x] Verificar a renderização dos diagramas Mermaid.
- [x] Registrar a consolidação documental em commit.

#### Resultados da validação documental

Validação realizada em 9 de dezembro de 2026.

| Verificação | Resultado |
| ----------- | --------- |
| Links relativos | 5/5 válidos |
| Referências a arquivos de implementação | 14/14 válidas |
| Blocos de código | 37 verificados |
| Tabelas | 19 verificadas |
| Problemas estruturais identificados | 0 |
| Diagramas Mermaid | 1/1 renderizado |

O diagrama foi renderizado no Mermaid Live Editor,
sem erros aparentes de sintaxe ou apresentação.

As verificações estruturais foram realizadas por
scripts locais, sem instalação de dependências.

A renderização diretamente no GitHub ainda não
foi verificada.

#### Preparação da integração

- [ ] Confirmar a disponibilidade de pontos de recuperação.
- [ ] Verificar o estado atualizado da main.
- [ ] Simular a integração em uma branch separada.
- [ ] Resolver eventuais conflitos de integração.
- [ ] Executar as validações necessárias após a integração simulada.
- [ ] Revisar o conjunto final de alterações.
- [ ] Preparar o Pull Request para revisão.

#### Critérios de conclusão

A etapa 4.4 deverá ser considerada concluída quando a documentação
estiver consistente com a implementação, as validações necessárias
forem realizadas e a integração estiver preparada para revisão.

A integração definitiva com a main deverá ocorrer somente após
a aprovação das alterações.

Falhas sistemáticas de alocação ainda não foram avaliadas por
injeção de falhas. Essa limitação deverá permanecer registrada,
sem representar uma garantia de recuperação em qualquer condição.

As etapas posteriores serão responsáveis pela resolução de
bibliotecas externas, API nativa, ABI versionada, SDK e
carregamento dinâmico.

#### Organização das entregas

O desenvolvimento do sistema de bibliotecas está organizado
em três entregas progressivas.

| Entrega | Escopo | Situação |
| ------- | ------ | -------- |
| 1 | Arquitetura interna, ciclo de vida e recuperação | Em consolidação |
| 2 | Resolução externa, API nativa, ABI e carregamento dinâmico | Planejada |
| 3 | SDK, ferramentas, exemplos e integração de projetos externos | Planejada |

A primeira entrega deverá estabelecer uma base interna validada
e integrada à main.

A segunda entrega deverá permitir o desenvolvimento e o
carregamento de uma primeira biblioteca nativa externa funcional,
sem exigir sua incorporação ao executável da Hurtip.

A terceira entrega deverá facilitar o desenvolvimento independente
de bibliotecas por colaboradores e projetos externos.

A biblioteca Vector poderá ser utilizada como candidata experimental
para validar a integração de projetos externos.

As seções seguintes representam áreas de desenvolvimento.
Sua numeração não estabelece uma ordem rígida de implementação.

A distribuição de bibliotecas Hurtip e híbridas deverá evoluir
conforme os contratos de resolução e integração forem definidos.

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
- Na etapa 4.3.3, a propriedade das ASTs e dos ambientes ainda não
  estava centralizada. Essa limitação foi resolvida na etapa 4.3.4.
- Falhas de alocação não foram simuladas sistematicamente.

### 7.11. Validação da etapa 4.3.4

A centralização dos recursos e do ciclo de vida dos módulos
foi validada incrementalmente em Linux, utilizando GCC 14.2.0
e compilação Debug.

Cada marco de implementação foi acompanhado de testes de
regressão e de validações com sanitizadores.

#### Histórico das validações

| Marco | Commit | Convencional | ASan e UBSan |
| ----- | ------ | ------------ | ------------ |
| ModuleRecord | `09997ef` | 237/237 | 237/237 |
| Ambientes persistentes | `26ab916` | 237/237 | 237/237 |
| Propriedade das ASTs | `dd76c71` | 237/237 | 237/237 |
| Estados de carregamento | `c9cbd1f` | 237/237 | 237/237 |
| Rollback de módulos | `550918b` | 237/237 | 237/237 |

#### Resultado final

Commit de referência: `550918b`.

Data da validação: 9 de dezembro de 2026.

| Métrica | Convencional | Com sanitizadores |
| ------- | -----------: | ----------------: |
| Testes registrados | 237 | 237 |
| Testes aprovados | 237 | 237 |
| Testes com falha | 0 | 0 |
| Taxa de aprovação | 100% | 100% |
| Tempo registrado | 7,71 s | 10,82 s |

A compilação instrumentada utilizou AddressSanitizer,
UndefinedBehaviorSanitizer e detecção de vazamentos.

O PIE foi desabilitado exclusivamente na compilação
de diagnóstico.

A inspeção do log não identificou os diagnósticos pesquisados
relacionados aos sanitizadores.

#### Ampliação dos testes unitários

O teste module_manager_unit_tests passou a executar
78 cenários internos.

A cobertura inclui:

- Registro e compartilhamento de recursos entre aliases.
- Inicialização e consulta de ambientes persistentes.
- Transferência e destruição das ASTs.
- Preservação dos recursos enquanto existirem aliases.
- Limpeza dos recursos após a remoção do último alias.
- Transições entre os estados Loading e Loaded.
- Rejeição de transições inválidas.
- Rollback de módulos incompletos.
- Proteção de módulos carregados.
- Limpeza de múltiplos aliases.
- Liberação dos recursos durante o rollback.
- Registro de uma identidade após falha anterior.

#### Ampliação dos testes de recuperação

O teste interpreter_module_recovery passou a executar
10 cenários internos.

A cobertura inclui a recuperação após falhas de execução,
erros léxicos, erros sintáticos e dependências circulares.

Também foram validados o recarregamento de arquivos corrigidos,
a remoção de funções registradas antes da falha e a preservação
de módulos e dependências carregados com sucesso.

Os cenários internos dos dois executáveis não representam
testes adicionais à contagem de 237 testes do CTest.

#### Execução isolada

```bash
ctest --test-dir build --output-on-failure -R '^(module_manager_unit_tests|interpreter_module_recovery)$'
```

#### Limites dos resultados

Os resultados representam os cenários executados nas
configurações utilizadas durante a validação.

A aprovação dos testes e a ausência dos diagnósticos
pesquisados não constituem prova da ausência de defeitos.

A validação no Windows permanece pendente.

A cobertura específica do isolamento entre instâncias
independentes do Interpreter ainda deverá ser confirmada.

Falhas de alocação não foram submetidas a testes
sistemáticos de injeção de falhas.

Novas alterações no runtime, nos testes ou na integração
com a main exigirão novas validações.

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
| Centralização do ciclo de vida dos módulos | Implementada e validada em Linux |
| Estrutura unificada ModuleRecord | Implementada e validada em Linux |
| Centralização dos ambientes persistentes | Implementada e validada em Linux |
| Centralização da propriedade das ASTs | Implementada e validada em Linux |
| Centralização dos estados de carregamento | Implementada e validada em Linux |
| Rollback de módulos incompletos | Implementada e validada em Linux |
| Proteção de módulos carregados durante rollback | Implementada e validada em Linux |
| Recarregamento após correção do módulo | Implementada e validada em Linux |
| Recuperação após falhas léxicas e sintáticas | Implementada e validada em Linux |
| Recuperação após dependências circulares | Implementada e validada em Linux |
| Isolamento entre instâncias do Interpreter | Cobertura específica a confirmar |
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

### 9.1. Decisões arquiteturais

As decisões seguintes foram estabelecidas durante as etapas
4.3.3 e 4.3.4 para orientar a evolução da arquitetura interna.

#### Identidade dos módulos

Cada módulo é identificado pela chave correspondente ao seu
caminho resolvido.

Aliases representam formas de acesso ao módulo e não
instâncias independentes de seus recursos.

Essa decisão evita a duplicação de registros e preserva
a consistência do estado compartilhado.

#### Centralização dos recursos

O ModuleManager centraliza os recursos persistentes dos
módulos por meio de ModuleRecord.

O Interpreter permanece responsável pela execução da
linguagem e pela coordenação do carregamento.

Essa separação reduz responsabilidades duplicadas e
estabelece limites entre execução e armazenamento.

#### Propriedade e vida útil

| Recurso | Modelo de propriedade |
| ------- | --------------------- |
| ModuleRecord | Gerenciado pelo ModuleManager |
| AST do módulo | Propriedade exclusiva |
| Ambiente persistente | Propriedade compartilhada |
| Declarações referenciadas pelo FunctionRegistry | Referências não proprietárias |
| ModuleNamespace | Associação entre alias e identidade |

A ordem de destruição dos recursos deve preservar a
validade das referências durante sua utilização.

#### Compartilhamento entre aliases

Aliases associados à mesma identidade compartilham
o registro de funções e o ambiente persistente.

Declarações duplicadas de funções no mesmo módulo
são rejeitadas independentemente do alias utilizado.

Módulos com identidades distintas mantêm registros
independentes.

#### Estados de carregamento

O ciclo de vida atual utiliza os estados Loading e Loaded.

A ausência de registro representa uma identidade que
não está registrada no ModuleManager.

Um estado Failed persistente não foi introduzido,
pois registros incompletos são removidos durante
a recuperação.

#### Recuperação após falhas

O contexto de execução deve ser restaurado antes
da remoção dos recursos do módulo incompleto.

O rollback atua exclusivamente sobre registros
no estado Loading.

Módulos carregados com sucesso e dependências
inicializadas anteriormente devem ser preservados.

A recuperação não constitui uma transação global.

#### Separação entre arquitetura interna e contrato público

As estruturas internas do runtime não constituem
uma API ou ABI pública para bibliotecas externas.

A definição dos contratos públicos deverá ocorrer
nas etapas específicas de desenvolvimento da API
nativa e da ABI versionada.

A arquitetura interna poderá continuar evoluindo
sem estabelecer prematuramente compromissos de
compatibilidade binária.

#### Evolução incremental

Alterações arquiteturais devem ser realizadas em
marcos pequenos, acompanhados de testes e pontos
de recuperação.

Novas abstrações devem responder a necessidades
identificadas na implementação.

Mudanças semânticas devem ser documentadas,
testadas e revisadas antes da integração.

### 9.2. Limitações conhecidas

As limitações seguintes representam o estado da implementação
ao final da etapa 4.3.4.

Seu registro permite distinguir os contratos implementados,
os comportamentos validados e as necessidades futuras.

#### Escopo da recuperação

O rollback atua sobre registros de módulos incompletos.

A recuperação não constitui uma transação global e não
desfaz automaticamente:

- Saídas produzidas durante a execução.
- Alterações realizadas em outros módulos.
- Registros de aliases de bibliotecas nativas.
- Carregamentos de dependências concluídos com sucesso.

A preservação das dependências carregadas constitui
o comportamento atual do sistema.

#### Tratamento de exceções

A operação rollbackModuleLoad possui contrato noexcept.

Esse contrato estabelece que nenhuma exceção deve escapar
da operação, mas não garante a recuperação diante de
qualquer condição de falha do processo.

Uma exceção que viole esse contrato poderá resultar
no encerramento do processo.

Falhas de alocação ainda não foram avaliadas por meio
de testes sistemáticos de injeção de falhas.

#### Propriedade e referências internas

O FunctionRegistry utiliza referências não proprietárias
às declarações de funções.

A validade dessas referências depende da preservação
dos objetos referenciados durante sua utilização.

As interfaces internas que recebem registros de funções
não verificam automaticamente a origem ou a propriedade
das declarações referenciadas.

A consulta da AST também não transfere sua propriedade.

Esses contratos deverão ser preservados durante futuras
alterações nas interfaces internas.

#### Complexidade das operações

A remoção de aliases associados a um módulo durante
o rollback utiliza uma busca linear nos namespaces.

A identificação do último alias associado a uma identidade
também utiliza uma busca linear.

Essas operações poderão ser reavaliadas caso sejam
identificadas necessidades de desempenho.

Não foram realizados benchmarks específicos para
determinar seus limites de escalabilidade.

#### Isolamento e concorrência

A arquitetura mantém os registros internos associados
às respectivas instâncias do Interpreter e ModuleManager.

A cobertura específica do isolamento entre instâncias
independentes do Interpreter ainda deverá ser confirmada.

A implementação atual não estabelece um contrato de
segurança para acesso concorrente às estruturas internas.

#### Cobertura das validações

As validações da etapa 4.3.4 foram realizadas em Linux.

A suíte convencional e a suíte com sanitizadores
aprovaram 237 de 237 testes em cada configuração.

Esses resultados não constituem prova da ausência
de defeitos em todos os caminhos de execução.

A inspeção dos logs não identificou os diagnósticos
pesquisados, mas a propagação de diagnósticos pelos
executores de testes não foi auditada integralmente.

A validação no Windows permanece pendente.

A cobertura específica do carregamento de arquivos
completamente vazios também poderá ser ampliada.

#### Bibliotecas externas

A arquitetura atual constitui uma infraestrutura interna.

Ainda não foram implementados:

- Resolução de bibliotecas externas por nome.
- API pública para bibliotecas nativas externas.
- ABI C versionada.
- SDK para desenvolvimento independente.
- Carregamento dinâmico multiplataforma.
- Distribuição de bibliotecas híbridas.
- Gerenciamento de pacotes e dependências.

As estruturas internas existentes não devem ser
interpretadas como contratos públicos estáveis.

#### Tratamento das limitações

As limitações registradas não representam necessariamente
defeitos que exijam correção imediata.

Sua priorização deverá considerar os requisitos da
entrega atual, os riscos identificados e as necessidades
das etapas posteriores.

Novas decisões deverão ser documentadas e acompanhadas
das validações pertinentes.

## 10. Próximos passos imediatos

O desenvolvimento encontra-se na etapa 4.4, dedicada à
consolidação da arquitetura interna do sistema de bibliotecas.

A implementação da etapa 4.3.4 está concluída e validada em Linux.

As próximas atividades incluem:

1. Confirmar a cobertura do isolamento entre interpretadores.
2. Preparar e realizar a validação no Windows.
3. Verificar o estado atualizado da main.
4. Simular a integração em uma branch separada.
5. Executar novamente as validações necessárias.
6. Preparar o Pull Request para revisão.

A integração definitiva com a main deverá ocorrer somente
após a revisão e aprovação das alterações.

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

Após a inclusão dos arquivos pertinentes no índice do Git:

```bash
git diff --cached --check &&
git diff --cached --stat &&
git diff --cached
```

A suíte convencional e a suíte com sanitizadores foram
aprovadas na implementação registrada no commit `550918b`.

Novas alterações no código, nos testes ou na integração
com a main deverão ser acompanhadas de novas validações.

Após a conclusão da primeira entrega, o desenvolvimento
poderá avançar para a resolução de bibliotecas externas.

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
- Etapa atual: 4.4 — Consolidação, testes e documentação
- Atividade atual: 4.4.7 — Preparação da validação multiplataforma
- Último commit de implementação validado: `550918b`
- Situação: implementação da etapa 4.3 concluída; consolidação em andamento
- Última suíte convencional: 237/237 testes aprovados
- Última suíte com sanitizadores: 237/237 testes aprovados
- Auditoria do log: nenhum diagnóstico pesquisado encontrado
- Validação no Windows: pendente
- Próxima atividade: preparação da integração com a main

> Documento de desenvolvimento em evolução. Atualize a arquitetura, o roteiro,
> os commits e os resultados de testes conforme cada etapa for concluída.
> Funcionalidades planejadas não devem ser consideradas implementadas até que
> sua integração e validação sejam confirmadas.
