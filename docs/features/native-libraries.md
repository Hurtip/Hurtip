# Bibliotecas nativas

A Hurtip possui um sistema de importação de bibliotecas nativas registradas no
interpretador.

A instrução `import` permite incorporar essas bibliotecas ao programa.

Diferentemente de `load`, que carrega arquivos `.hurtip`, o `import` atual
utiliza um sistema de registro de funções implementadas em C++.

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

A biblioteca nativa `math` fornece funções matemáticas que utilizam valores
numéricos de dupla precisão (`double`).

### Operações aritméticas

| Função           | Descrição                        |
| ---------------- | -------------------------------- |
| `math.sum(a, b)` | Soma dois valores                |
| `math.sub(a, b)` | Subtrai dois valores             |
| `math.mul(a, b)` | Multiplica dois valores          |
| `math.div(a, b)` | Divide dois valores              |
| `math.inv(x)`    | Calcula o inverso multiplicativo |
| `math.mod(a, b)` | Calcula o resto da divisão       |
| `math.abs(x)`    | Retorna o valor absoluto         |
| `math.sign(x)`   | Retorna o sinal do valor         |

### Potências, raízes e exponenciais

| Função             | Descrição                       |
| ------------------ | ------------------------------- |
| `math.pow(a, b)`   | Calcula uma potência            |
| `math.sqrt(x)`     | Calcula a raiz quadrada         |
| `math.cbrt(x)`     | Calcula a raiz cúbica           |
| `math.exp(x)`      | Calcula a exponencial de base e |
| `math.hypot(a, b)` | Calcula a hipotenusa            |

### Funções logarítmicas

| Função                | Descrição                                 |
| --------------------- | ----------------------------------------- |
| `math.log(x)`         | Calcula o logaritmo natural               |
| `math.log2(x)`        | Calcula o logaritmo de base 2             |
| `math.log10(x)`       | Calcula o logaritmo de base 10            |
| `math.logHypot(a, b)` | Calcula o logaritmo natural da hipotenusa |

### Funções trigonométricas

| Função             | Descrição                                   |
| ------------------ | ------------------------------------------- |
| `math.sin(x)`      | Calcula o seno                              |
| `math.cos(x)`      | Calcula o cosseno                           |
| `math.tan(x)`      | Calcula a tangente                          |
| `math.asin(x)`     | Calcula o arco seno                         |
| `math.acos(x)`     | Calcula o arco cosseno                      |
| `math.atan(x)`     | Calcula o arco tangente                     |
| `math.atan2(y, x)` | Calcula o ângulo considerando os quadrantes |

As funções trigonométricas utilizam radianos.

### Funções hiperbólicas

| Função          | Descrição                           |
| --------------- | ----------------------------------- |
| `math.sinh(x)`  | Calcula o seno hiperbólico          |
| `math.cosh(x)`  | Calcula o cosseno hiperbólico       |
| `math.tanh(x)`  | Calcula a tangente hiperbólica      |
| `math.asinh(x)` | Calcula o arco seno hiperbólico     |
| `math.acosh(x)` | Calcula o arco cosseno hiperbólico  |
| `math.atanh(x)` | Calcula o arco tangente hiperbólico |

### Funções de arredondamento

| Função          | Descrição                                                            |
| --------------- | -------------------------------------------------------------------- |
| `math.floor(x)` | Arredonda em direção ao infinito negativo                            |
| `math.ceil(x)`  | Arredonda em direção ao infinito positivo                            |
| `math.round(x)` | Arredonda para o inteiro mais próximo, com empates afastados de zero |
| `math.trunc(x)` | Arredonda em direção a zero                                          |

### Constantes matemáticas

| Função       | Descrição                 |
| ------------ | ------------------------- |
| `math.PI()`  | Retorna o valor de pi     |
| `math.E()`   | Retorna o número de Euler |
| `math.PHI()` | Retorna a proporção áurea |

### Comportamento numérico

As operações matemáticas seguem a semântica de ponto flutuante IEEE 754 e os
comportamentos aplicáveis das funções matemáticas padrão do C++.

A divisão por zero e operações fora do domínio matemático podem produzir NaN ou
infinito, sem interromper a execução do programa.

| Operação              | Resultado         |
| --------------------- | ----------------- |
| `math.div(1, 0)`      | Infinito positivo |
| `math.div(-1, 0)`     | Infinito negativo |
| `math.div(0, 0)`      | NaN               |
| `math.inv(0)`         | Infinito positivo |
| `math.log(0)`         | Infinito negativo |
| `math.logHypot(0, 0)` | Infinito negativo |
| `math.sqrt(-1)`       | NaN               |
| `math.asin(2)`        | NaN               |
| `math.acos(4)`        | NaN               |
| `math.acosh(-1)`      | NaN               |
| `math.atanh(3)`       | NaN               |
| `math.mod(1, 0)`      | NaN               |
| `math.pow(0, 0)`      | `1`               |

### Valores numéricos especiais

As operações matemáticas podem receber e produzir:

- NaN (Not a Number).
- Infinito positivo e negativo.
- Zero positivo e negativo.
- Valores subnormais.

Resultados de overflow podem produzir infinito, enquanto resultados de underflow
podem produzir valores subnormais ou zero.

NaN e infinito são valores numéricos obtidos durante a execução, não palavras
reservadas ou literais específicos da linguagem.

A Hurtip padroniza a representação textual de NaN, infinitos e zeros com sinal.

### Estabilidade numérica de logHypot

A função `math.logHypot(a, b)` utiliza uma formulação escalonada para calcular o
logaritmo natural da hipotenusa.

Essa implementação evita o overflow intermediário da hipotenusa e melhora a
precisão com valores subnormais.

| Operação                          | Resultado aproximado |
| --------------------------------- | -------------------: |
| `math.logHypot(3, 4)`             |   1.6094379124341003 |
| `math.logHypot(1.7e308, 1.7e308)` |   710.07341048350816 |
| `math.logHypot(1e-320, 1e-320)`   |  -736.48066730069399 |
| `math.logHypot(5e-324, 5e-324)`   |  -744.09349833110127 |
| `math.logHypot(1, 1e-10)`         |                5e-21 |

Os comportamentos especiais de NaN, infinito e zero são preservados.

Possíveis cancelamentos numéricos próximos da hipotenusa unitária permanecem
como uma limitação de precisão.

### Casos especiais de propagação

NaN normalmente se propaga pelas operações matemáticas. Entretanto, algumas
funções possuem comportamentos específicos.

| Operação                       | Resultado         |
| ------------------------------ | ----------------- |
| `math.pow(nan, 0)`             | `1`               |
| `math.pow(1, nan)`             | `1`               |
| `math.pow(infinity, 0)`        | `1`               |
| `math.pow(1, infinity)`        | `1`               |
| `math.pow(0, infinity)`        | `0`               |
| `math.hypot(infinity, nan)`    | Infinito positivo |
| `math.logHypot(infinity, nan)` | Infinito positivo |
| `math.sign(nan)`               | NaN               |
| `math.sign(negativeZero)`      | Zero negativo     |
| `math.sign(infinity)`          | `1`               |
| `math.sign(negativeInfinity)`  | `-1`              |

Os identificadores `nan`, `infinity`, `negativeInfinity` e `negativeZero`
representam variáveis contendo valores numéricos especiais.

### Validações e limitações

- As funções validam a quantidade e os tipos dos argumentos recebidos.
- Argumentos de tipos incompatíveis geram erros de execução.
- Não são realizadas conversões implícitas de strings ou booleanos para números.
- NaN e infinito são aceitos como argumentos numéricos.
- Resultados matemáticos não finitos não geram automaticamente erros de
  execução.
- As operações estão sujeitas aos limites de representação e precisão dos
  números de dupla precisão.

### Exemplos de utilização

#### Operações convencionais

```hurtip
import "math"

view(math.sum(10, 20))
view(math.sqrt(81))
view(math.pow(2, 3))
view(math.hypot(3, 4))
```

Resultado:

```text
30
9
8
5
```

#### Operações com valores especiais

```hurtip
import "math"

create infinity = math.div(1, 0)
create nan = math.div(0, 0)
create negativeZero = -1 * 0

view(infinity)
view(nan)
view(negativeZero)

view(math.pow(nan, 0))
view(math.hypot(infinity, nan))
view(math.sign(negativeZero))
```

Exemplo de saída:

```text
inf
nan
-0
1
inf
-0
```

A saída utiliza `nan`, `inf`, `-inf`, `0` e `-0` para representar os respectivos
valores especiais.

## Biblioteca string

A biblioteca nativa `string` fornece funções para manipulação, consulta e
conversão de strings.

| Função                            | Descrição                                                                      | Exemplo                              |
| --------------------------------- | ------------------------------------------------------------------------------ | ------------------------------------ |
| `string.indexOf(str, search)`     | Retorna a primeira posição encontrada ou `-1`                                  | `string.indexOf("Hurtip", "ti")`     |
| `string.lastIndexOf(str, search)` | Retorna a última posição encontrada ou `-1`                                    | `string.lastIndexOf("banana", "a")`  |
| `string.charAt(str, index)`       | Retorna o caractere na posição informada                                       | `string.charAt("Hurtip", 0)`         |
| `string.slice(str, start, end)`   | Extrai uma parte da string, com índice final exclusivo                         | `string.slice("Hurtip", 0, 3)`       |
| `string.reverse(str)`             | Inverte a string                                                               | `string.reverse("Hurtip")`           |
| `string.length(str)`              | Retorna o tamanho da string em bytes                                           | `string.length("Hurtip")`            |
| `string.includes(str, search)`    | Verifica se a string contém determinado trecho                                 | `string.includes("Hurtip", "tip")`   |
| `string.startsWith(str, search)`  | Verifica se a string começa com determinado trecho                             | `string.startsWith("Hurtip", "Hur")` |
| `string.isNumeric(str)`           | Verifica se a string representa um número válido, incluindo notação científica | `string.isNumeric("1e3")`            |
| `string.toNumber(str)`            | Converte uma string numérica em número, incluindo notação científica           | `string.toNumber("3.848192e+12")`    |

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
- `charAt()` aceita índices inteiros não negativos menores que o tamanho da
  string.
- `slice()` aceita índices inteiros não negativos dentro do tamanho da string,
  desde que o índice inicial não seja maior que o final.
- `slice()` inclui a posição inicial e exclui a posição final.
- `isNumeric()` e `toNumber()` aceitam números inteiros, decimais e em notação
  científica, com sinal opcional.
- A notação científica aceita os indicadores `e` e `E`, expoentes positivos e
  negativos e expoentes com sinal explícito.
- Formatos como `.5` e `5.` não são aceitos.
- Espaços, `NaN` e `Infinity` não são aceitos como strings numéricas.
- `toNumber()` rejeita valores fora do intervalo representável e resultados não
  finitos.
- As operações de tamanho, posição, extração e inversão trabalham com bytes.
  Portanto, não garantem comportamento correto para caracteres UTF-8 multibyte.

## Biblioteca types

A biblioteca nativa `types` fornece funções para identificação de tipos e
classificação de valores numéricos.

### Identificação de tipos

| Função                   | Descrição                           |
| ------------------------ | ----------------------------------- |
| `types.typeof(value)`    | Retorna o tipo do valor como string |
| `types.isNumber(value)`  | Verifica se o valor é numérico      |
| `types.isString(value)`  | Verifica se o valor é uma string    |
| `types.isBoolean(value)` | Verifica se o valor é booleano      |
| `types.isArray(value)`   | Verifica se o valor é um array      |

A função `typeof()` identifica os seguintes tipos:

| Tipo      | Exemplo      |
| --------- | ------------ |
| `number`  | `10`, `3.14` |
| `string`  | `"Hurtip"`   |
| `boolean` | `10 == 10`   |
| `array`   | `[1, 2, 3]`  |

### Classificação numérica

| Função                    | Descrição                                           |
| ------------------------- | --------------------------------------------------- |
| `types.isNaN(value)`      | Verifica se o valor é NaN                           |
| `types.isInfinity(value)` | Verifica se o valor é infinito positivo ou negativo |
| `types.isFinite(value)`   | Verifica se o valor é um número finito              |

NaN e infinito pertencem ao tipo `number`, mesmo não representando números
finitos.

| Valor             | `typeof()` | `isNumber()` | `isFinite()` | `isNaN()` | `isInfinity()` |
| ----------------- | ---------- | ------------ | ------------ | --------- | -------------- |
| Número finito     | number     | true         | true         | false     | false          |
| NaN               | number     | true         | false        | true      | false          |
| Infinito positivo | number     | true         | false        | false     | true           |
| Infinito negativo | number     | true         | false        | false     | true           |
| String            | string     | false        | false        | false     | false          |
| Booleano          | boolean    | false        | false        | false     | false          |
| Array             | array      | false        | false        | false     | false          |

### Exemplos de utilização

```hurtip
import "types"

view(types.typeof(10))
view(types.typeof("Hurtip"))
view(types.typeof(10 == 10))
view(types.typeof([1, 2, 3]))

view(types.isNumber(10))
view(types.isNumber("10"))
```

Resultado:

```text
number
string
boolean
array
true
false
```

### Valores numéricos especiais

```hurtip
import "types"

create nan = 0 / 0
create infinity = 1 / 0

view(types.typeof(nan))
view(types.isNumber(nan))
view(types.isNaN(nan))
view(types.isInfinity(infinity))
view(types.isFinite(infinity))
```

Resultado:

```text
number
true
true
true
false
```

### Importação com alias

```hurtip
import "types" as t

view(t.isNumber(10))
```

### Validações e limitações

- Todas as funções exigem exatamente um argumento.
- A função `typeof()` retorna uma string.
- As demais funções retornam valores booleanos.
- Não são realizadas conversões implícitas entre tipos.
- NaN e infinito são classificados como valores numéricos.
- As funções de classificação numérica retornam `false` para valores não
  numéricos.
- A identificação de tipos acompanha os tipos disponíveis no runtime da
  linguagem.

## Parser numérico compartilhado

A Hurtip possui um módulo numérico compartilhado responsável pela validação e
conversão de valores numéricos.

Os arquivos que compõem esse módulo são:

- `include/hurtip/numeric.hpp`
- `src/numeric/numeric.cpp`

Esse parser é utilizado tanto pela biblioteca `string` quanto pelo interpretador
para converter literais numéricos, evitando a duplicação da lógica de validação
e conversão.

## Registro de bibliotecas

As bibliotecas nativas são registradas no interpretador por meio de uma
interface interna.

O registro centralizado é realizado por `registerStandardLibraries()`, mantendo
a inicialização das bibliotecas separada do arquivo principal da aplicação.

## Estado das bibliotecas

| Recurso                                          | Estado           |
| ------------------------------------------------ | ---------------- |
| `import` de bibliotecas nativas                  | Implementado     |
| Importação com alias                             | Implementada     |
| Registro de funções nativas                      | Implementado     |
| Registro centralizado de bibliotecas             | Implementado     |
| Biblioteca nativa `math`                         | Implementada     |
| Funções aritméticas                              | Implementadas    |
| Funções trigonométricas e hiperbólicas           | Implementadas    |
| Funções exponenciais e logarítmicas              | Implementadas    |
| Potências e raízes                               | Implementadas    |
| Funções de arredondamento                        | Implementadas    |
| Constantes matemáticas                           | Implementadas    |
| Tratamento de valores numéricos especiais        | Implementado     |
| Biblioteca nativa `string`                       | Implementada     |
| Funções de manipulação de strings                | Implementadas    |
| Conversão e validação numérica de strings        | Implementadas    |
| Parser numérico compartilhado                    | Implementado     |
| Reconhecimento de literais em notação científica | Implementado     |
| Conversão de literais em notação científica      | Implementada     |
| Carregamento dinâmico de bibliotecas             | Não implementado |
| API pública para bibliotecas de terceiros        | Não implementada |
| Biblioteca nativa `types`                        | Implementada     |
| Identificação de tipos                           | Implementada     |
| Classificação de valores numéricos especiais     | Implementada     |

## Documentação relacionada

- [Sistema de módulos](../modules.md)
- [Arquitetura](../architecture.md)
- [Referência da linguagem](../language-reference.md)
- [Diagnósticos](../diagnostics.md)
