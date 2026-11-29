# Bibliotecas nativas

A Hurtip possui um sistema de importação de bibliotecas nativas registradas no interpretador.

A instrução `import` permite incorporar essas bibliotecas ao programa.

Diferentemente de `load`, que carrega arquivos `.hurtip`, o `import` atual utiliza um sistema de registro de funções implementadas em C++.

## Importação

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

| Função | Descrição | Exemplo |
|---|---|---|
| `math.sum(a, b)` | Soma dois valores numéricos | `math.sum(10, 20)` |

Resultado do exemplo:

```text
30
```

A função valida a quantidade e os tipos dos argumentos recebidos. Quando a chamada é inválida, o interpretador apresenta uma mensagem de erro.

## Biblioteca string

A biblioteca nativa `string` fornece funções para manipulação, consulta e conversão de strings.

| Função | Descrição | Exemplo |
|---|---|---|
| `string.indexOf(str, search)` | Retorna a primeira posição encontrada ou `-1` | `string.indexOf("Hurtip", "ti")` |
| `string.lastIndexOf(str, search)` | Retorna a última posição encontrada ou `-1` | `string.lastIndexOf("banana", "a")` |
| `string.charAt(str, index)` | Retorna o caractere na posição informada | `string.charAt("Hurtip", 0)` |
| `string.slice(str, start, end)` | Extrai uma parte da string, com índice final exclusivo | `string.slice("Hurtip", 0, 3)` |
| `string.reverse(str)` | Inverte a string | `string.reverse("Hurtip")` |
| `string.length(str)` | Retorna o tamanho da string em bytes | `string.length("Hurtip")` |
| `string.includes(str, search)` | Verifica se a string contém determinado trecho | `string.includes("Hurtip", "tip")` |
| `string.startsWith(str, search)` | Verifica se a string começa com determinado trecho | `string.startsWith("Hurtip", "Hur")` |
| `string.isNumeric(str)` | Verifica se a string representa um número válido, incluindo notação científica | `string.isNumeric("1e3")` |
| `string.toNumber(str)` | Converte uma string numérica em número, incluindo notação científica | `string.toNumber("3.848192e+12")` |

Exemplo de utilização:

```hurtip
import "string"

create text = "Hurtip"

view(string.length(text))
view(string.charAt(text, 0))
view(string.slice(text, 0, 3))
view(string.reverse(text))
view(string.includes(text, "tip"))
view(string.startsWith(text, "Hur"))
view(string.indexOf(text, "ti"))
view(string.lastIndexOf("banana", "a"))
view(string.isNumeric("12.5"))
view(string.toNumber("12.5"))
```

### Notação científica

```hurtip
import "string"

view(string.isNumeric("1e3"))
view(string.isNumeric("3.848192e+12"))

view(string.toNumber("1e+1"))
view(string.toNumber("1e-250"))
view(string.toNumber("3.848192e+12"))
```

### Validações e limitações

- As funções exigem a quantidade e os tipos de argumentos esperados.
- `charAt()` aceita índices inteiros não negativos menores que o tamanho da string.
- `slice()` aceita índices inteiros não negativos dentro do tamanho da string, desde que o índice inicial não seja maior que o final.
- `slice()` inclui a posição inicial e exclui a posição final.
- `isNumeric()` e `toNumber()` aceitam números inteiros, decimais e em notação científica, com sinal opcional.
- A notação científica aceita os indicadores `e` e `E`, expoentes positivos e negativos e expoentes com sinal explícito.
- Formatos como `.5` e `5.` não são aceitos.
- Espaços, `NaN` e `Infinity` não são aceitos como strings numéricas.
- `toNumber()` rejeita valores fora do intervalo representável e resultados não finitos.
- As operações de tamanho, posição, extração e inversão trabalham com bytes. Portanto, não garantem comportamento correto para caracteres UTF-8 multibyte.

## Parser numérico compartilhado

A Hurtip possui um módulo numérico compartilhado responsável pela validação e conversão de valores numéricos.

Os arquivos que compõem esse módulo são:

- `include/hurtip/numeric.hpp`
- `src/numeric.cpp`

Esse parser é utilizado tanto pela biblioteca `string` quanto pelo interpretador para converter literais numéricos, evitando a duplicação da lógica de validação e conversão.

## Registro de bibliotecas

As bibliotecas nativas são registradas no interpretador por meio de uma interface interna.

O registro centralizado é realizado por `registerStandardLibraries()`, mantendo a inicialização das bibliotecas separada do arquivo principal da aplicação.

## Estado das bibliotecas

| Recurso | Estado |
|---|---|
| `import` de bibliotecas nativas | Implementado |
| Importação com alias | Implementada |
| Registro de funções nativas | Implementado |
| Registro centralizado de bibliotecas | Implementado |
| Biblioteca nativa `math` | Implementada |
| Função `math.sum()` | Implementada |
| Biblioteca nativa `string` | Implementada |
| Funções de manipulação de strings | Implementadas |
| Conversão e validação numérica de strings | Implementadas |
| Parser numérico compartilhado | Implementado |
| Reconhecimento de literais em notação científica | Implementado |
| Conversão de literais em notação científica | Implementada |
| Carregamento dinâmico de bibliotecas | Não implementado |
| API pública para bibliotecas de terceiros | Não implementada |

## Documentação relacionada

- [Sistema de módulos](../modules.md)
- [Arquitetura](../architecture.md)
- [Referência da linguagem](../language-reference.md)
- [Diagnósticos](../diagnostics.md)
