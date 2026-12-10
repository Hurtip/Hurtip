# Sistema de módulos e bibliotecas

A Hurtip possui mecanismos separados para carregar arquivos da própria linguagem
e importar bibliotecas nativas.

Essa separação utiliza duas instruções: `load` e `import`.

## 1. Load — arquivos Hurtip

A instrução `load` carrega outros arquivos `.hurtip`:

```hurtip
load "modules/greeting.hurtip"

view("O módulo foi carregado com sucesso!")
```

O alias `as` permite associar um nome ao módulo:

```hurtip
load "modules/math.hurtip" as math

view(math.sum(10, 20))
```

### Utilização de bibliotecas escritas em Hurtip

O mecanismo `load` também permite utilizar bibliotecas desenvolvidas na própria
linguagem, desde que estejam disponíveis como arquivos `.hurtip`.

Isso permite que funcionalidades adicionais sejam implementadas e reutilizadas
sem necessariamente modificar o interpretador em C++.

Exemplo:

```hurtip
load "libraries/Objetos.hurtip" as obj

create person = obj.objectCreate(["name", "age"], ["João", 24])
```

## Ambientes persistentes

Cada módulo carregado possui um ambiente persistente associado ao seu caminho de
identificação.

Variáveis declaradas durante a execução do módulo continuam disponíveis nas
chamadas posteriores de suas funções.

As funções pertencentes a um módulo utilizam o ambiente correspondente como
ambiente ancestral. Cada chamada cria seu próprio ambiente local para parâmetros
e variáveis da função.

Essa estrutura separa o estado de diferentes módulos, mantendo a possibilidade
de acessar valores do ambiente global por meio da relação entre os ambientes.

Exemplo conceitual:

```hurtip
load "modules/counter.hurtip" as counter

view(counter.increment())
view(counter.increment())
view(counter.value())
```

O estado mantido pelo módulo pode ser reutilizado entre chamadas.

## Aliases e namespaces

Os módulos podem receber aliases utilizando `as`:

```hurtip
load "modules/math.hurtip" as mathematics

view(mathematics.sum(10, 20))
```

O namespace permite acessar funções do módulo sem misturar seus nomes
diretamente com as funções globais.

O interpretador também controla conflitos entre aliases de módulos e bibliotecas
nativas.

### Prioridade na resolução de funções

Dentro de um módulo, chamadas não qualificadas procuram primeiro uma função no
namespace atual.

Caso nenhuma função correspondente seja encontrada, a resolução continua no
registro global e, posteriormente, nas funções internas da linguagem.

Isso permite que módulos possuam funções com nomes coincidentes com funções
globais ou internas.

Uma função global também pode ocultar uma função interna utilizada por um módulo
que não possua uma função local de mesmo nome.

Chamadas qualificadas, como `math.sum()`, continuam selecionando a função do
namespace explicitamente indicado.

O shadowing não altera o isolamento dos ambientes de variáveis dos módulos.

## Resolução de caminhos

Os caminhos informados em `load` podem ser relativos ao arquivo que contém a
instrução:

```hurtip
load "modules/math.hurtip"
```

Os caminhos são normalizados e, quando possível, canonicalizados para
identificar módulos de maneira consistente.

## Reutilização de módulos

O interpretador mantém um registro dos módulos carregados.

Quando um módulo já carregado é solicitado novamente, sua estrutura registrada
pode ser reutilizada, evitando uma nova execução do arquivo.

Um alias adicional pode ser associado ao módulo já registrado.

## Dependências entre módulos

Um módulo pode carregar outros módulos, permitindo organizar dependências em
diferentes níveis.

Exemplo de organização:

```text
modules/
├── services/
│   └── math_service.hurtip
├── helpers/
│   └── calculator.hurtip
└── application.hurtip
```

O interpretador detecta dependências circulares para evitar ciclos de
carregamento indefinidos.

## Recuperação após falhas

Quando uma operação de carregamento falha, o interpretador restaura o contexto
anterior.

Isso inclui informações como:

- Caminho do arquivo atualmente executado.
- Namespace atual.
- Ambiente de execução anterior.
- Estado de carregamento do módulo.

Quando a inicialização falha, registros temporários são limpos para evitar que
um módulo parcialmente carregado permaneça registrado como válido.

## Recursos de load

- Carregamento de arquivos `.hurtip`.
- Aliases com `as`.
- Registro de funções por namespace.
- Chamadas de funções utilizando namespace.
- Resolução de caminhos relativos.
- Normalização e canonicalização de caminhos.
- Reutilização de módulos carregados.
- Ambientes persistentes por módulo.
- Separação dos ambientes de diferentes módulos.
- Preservação do estado entre chamadas.
- Resolução de dependências aninhadas.
- Detecção de dependências circulares.
- Verificação de conflitos entre aliases.
- Restauração do contexto após falhas.
- Limpeza de registros temporários em carregamentos malsucedidos.

## 2. Import — bibliotecas nativas

A instrução `import` incorpora bibliotecas nativas registradas no interpretador.

Diferentemente de `load`, que carrega arquivos `.hurtip`, o `import` utiliza
funções implementadas em C++.

Exemplo:

```hurtip
import "math"

create result = math.sum(10, 20)

view(result)
```

Também é possível utilizar aliases:

```hurtip
import "math" as mathematics

create result = mathematics.sum(10, 20)

view(result)
```

## Biblioteca math

A primeira biblioteca nativa implementada é `math`.

| Função           | Descrição                   | Exemplo            |
| ---------------- | --------------------------- | ------------------ |
| `math.sum(a, b)` | Soma dois valores numéricos | `math.sum(10, 20)` |

A função valida a quantidade e os tipos dos argumentos recebidos.

## Biblioteca string

A biblioteca nativa `string` disponibiliza operações para manipulação, consulta,
busca e conversão de strings.

| Função                            | Descrição                                                                      | Exemplo                              |
| --------------------------------- | ------------------------------------------------------------------------------ | ------------------------------------ |
| `string.length(str)`              | Retorna o comprimento da string                                                | `string.length("Hurtip")`            |
| `string.charAt(str, index)`       | Retorna o caractere na posição indicada                                        | `string.charAt("Hurtip", 0)`         |
| `string.slice(str, start, end)`   | Extrai uma parte da string utilizando índice final exclusivo                   | `string.slice("Hurtip", 0, 2)`       |
| `string.reverse(str)`             | Inverte a string                                                               | `string.reverse("Hurtip")`           |
| `string.includes(str, search)`    | Verifica se a string contém determinado conteúdo                               | `string.includes("Hurtip", "tip")`   |
| `string.startsWith(str, prefix)`  | Verifica se a string começa com determinado prefixo                            | `string.startsWith("Hurtip", "Hur")` |
| `string.indexOf(str, search)`     | Retorna a posição da primeira ocorrência                                       | `string.indexOf("Hurtip", "ti")`     |
| `string.lastIndexOf(str, search)` | Retorna a posição da última ocorrência                                         | `string.lastIndexOf("banana", "a")`  |
| `string.isNumeric(str)`           | Verifica se a string representa um número válido, incluindo notação científica | `string.isNumeric("3.848192e+12")`   |
| `string.toNumber(str)`            | Converte uma string numérica em número, incluindo notação científica           | `string.toNumber("1e-250")`          |

As funções validam os argumentos recebidos, incluindo tipos, quantidade de
argumentos, índices e intervalos.

A conversão numérica aceita números inteiros, decimais e em notação científica,
utilizando `e` ou `E`, com expoentes positivos e negativos.

Exemplos:

```hurtip
import "string"

view(string.isNumeric("1e3"))
view(string.isNumeric("3.848192e+12"))
view(string.toNumber("1e-250"))
view(string.toNumber("-2.5e-4"))
```

As operações atuais trabalham com bytes, utilizando `std::string`. Caracteres
UTF-8 multibyte podem ocupar mais de uma posição, e o comportamento Unicode
deverá ser definido em uma especificação futura da linguagem.

## Biblioteca types

A biblioteca nativa `types` permite identificar os tipos dos valores e
classificar valores numéricos especiais.

```hurtip
import "types"

view(types.typeof("Hurtip"))
view(types.isNumber(10))
view(types.isFinite(1 / 0))
```

NaN e infinito pertencem ao tipo `number`.

A descrição completa das funções está disponível em
[Bibliotecas nativas](features/native-libraries.md).

## Parser numérico compartilhado

A Hurtip possui uma implementação compartilhada para validação e conversão de
valores numéricos.

O parser é utilizado pela biblioteca `string` e pelo interpretador,
centralizando a lógica de reconhecimento e conversão de números.

Arquivos envolvidos:

- `include/hurtip/numeric.hpp`
- `src/numeric/numeric.cpp`

A implementação disponibiliza:

| Função            | Descrição                                                   |
| ----------------- | ----------------------------------------------------------- |
| `isValidNumber()` | Verifica se uma string possui uma estrutura numérica válida |
| `parseNumber()`   | Converte uma string numérica para `double`                  |

A conversão utiliza `std::from_chars` com `std::chars_format::general`.

O parser também trata sinais positivos, entradas inválidas e valores fora do
intervalo representável.

## Notação científica nos literais numéricos

Além das conversões realizadas pela biblioteca `string`, a própria linguagem
Hurtip reconhece números escritos em notação científica.

O Lexer identifica expoentes utilizando `e` ou `E`, com sinais positivos ou
negativos.

Exemplos:

```hurtip
view(1e+1)
view(1E-2)
view(1e-250)
view(3.848192e+12)
view(1e3)
view(2.5E+4)
view(1.25e-3)
```

O reconhecimento e a conversão desses literais utilizam o parser numérico
compartilhado.

Expoentes incompletos ou malformados são rejeitados durante a análise léxica.

## Registro de bibliotecas

As bibliotecas nativas são registradas no interpretador por meio de uma
interface interna.

O registro centralizado é realizado por `registerStandardLibraries()`, mantendo
a inicialização das bibliotecas separada do ponto de entrada da aplicação.

Atualmente, o registro contempla as bibliotecas `math`, `string` e `types`.

## Diferença entre load e import

| Instrução | Finalidade                               | Origem                |
| --------- | ---------------------------------------- | --------------------- |
| `load`    | Carregar módulos e arquivos do projeto   | Arquivos `.hurtip`    |
| `import`  | Importar bibliotecas nativas registradas | Implementações em C++ |

## Estado atual

| Recurso                                                        | Estado           |
| -------------------------------------------------------------- | ---------------- |
| `load` de arquivos `.hurtip`                                   | Implementado     |
| Alias de módulos com `as`                                      | Implementado     |
| Namespace de módulos                                           | Implementado     |
| Resolução de caminhos relativos                                | Implementada     |
| Normalização de caminhos                                       | Implementada     |
| Reutilização de módulos carregados                             | Implementada     |
| Ambientes persistentes por módulo                              | Implementados    |
| Preservação de estado entre chamadas                           | Implementada     |
| Dependências aninhadas                                         | Implementadas    |
| Detecção de dependências circulares                            | Implementada     |
| Recuperação após falhas                                        | Implementada     |
| `import` de bibliotecas nativas                                | Implementado     |
| Importação com alias                                           | Implementada     |
| Registro de funções nativas                                    | Implementado     |
| Registro centralizado de bibliotecas                           | Implementado     |
| Biblioteca nativa `math`                                       | Implementada     |
| Função `math.sum()`                                            | Implementada     |
| Biblioteca nativa `string`                                     | Implementada     |
| Métodos de manipulação e consulta de strings                   | Implementados    |
| Validação numérica com `string.isNumeric()`                    | Implementada     |
| Conversão numérica com `string.toNumber()`                     | Implementada     |
| Parser numérico compartilhado                                  | Implementado     |
| Reconhecimento de notação científica pelo Lexer                | Implementado     |
| Conversão de literais em notação científica pelo interpretador | Implementada     |
| Carregamento dinâmico de bibliotecas                           | Não implementado |
| API pública para bibliotecas de terceiros                      | Não implementada |
| Biblioteca nativa `types`                                      | Implementada     |
| Identificação de tipos                                         | Implementada     |
| Classificação de valores numéricos especiais                   | Implementada     |
