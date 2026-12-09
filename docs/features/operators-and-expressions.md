# Operadores e expressões

A Hurtip oferece operadores aritméticos, de comparação e lógicos, além de suporte a expressões compostas.

## Operadores aritméticos

| Operador | Operação | Exemplo |
|---|---|---|
| `+` | Adição | `10 + 5` |
| `-` | Subtração | `10 - 5` |
| `*` | Multiplicação | `10 * 5` |
| `/` | Divisão | `10 / 5` |

### Divisão por zero

A divisão entre valores numéricos segue a semântica de ponto flutuante
IEEE 754. A divisão por zero pode produzir infinito ou NaN, sem
interromper a execução do programa.

| Expressão | Resultado |
|---|---|
| `10 / 2` | `5` |
| `1 / 0` | Infinito positivo |
| `-1 / 0` | Infinito negativo |
| `0 / 0` | NaN |

Exemplo:

```hurtip
view(1 / 0)
view(-1 / 0)
view(0 / 0)
```

Exemplo de saída:

```text
inf
-inf
nan
```

A Hurtip utiliza `nan`, `inf` e `-inf` como
representações textuais padronizadas.

### Operações com valores numéricos especiais

Os operadores aritméticos podem receber e produzir NaN, infinito
positivo, infinito negativo e zeros com sinal.

```hurtip
create infinity = 1 / 0
create negativeInfinity = -1 / 0
create nan = 0 / 0
create negativeZero = -1 * 0
```

Considerando as variáveis declaradas anteriormente:

| Expressão | Resultado |
|---|---|
| `nan + 1` | NaN |
| `nan - 1` | NaN |
| `nan * 2` | NaN |
| `nan / 2` | NaN |
| `infinity + 1` | Infinito positivo |
| `infinity + negativeInfinity` | NaN |
| `infinity - infinity` | NaN |
| `infinity * 0` | NaN |
| `infinity / infinity` | NaN |
| `1 / infinity` | Zero positivo |
| `1 / negativeInfinity` | Zero negativo |
| `1 / negativeZero` | Infinito negativo |
| `negativeZero * 2` | Zero negativo |

NaN e infinito são valores numéricos produzidos durante a execução,
não literais específicos ou palavras reservadas da linguagem.

A produção de valores especiais não elimina a validação dos operandos.
Operações com tipos incompatíveis continuam gerando erros de execução.

## Números decimais

O Lexer reconhece números com parte decimal.

```hurtip
create price = 19.90
create tax = 2.50

create total = price + tax

view(total)
```

Números inteiros e decimais utilizam o tipo interno `double`.

## Notação científica

O Lexer também reconhece literais numéricos em notação científica, utilizando `e` ou `E` para indicar o expoente.

```hurtip
view(1e+1)
view(1E-2)
view(1e-250)
view(3.848192e+12)
```

A notação científica permite representar números muito grandes ou muito pequenos sem precisar escrever todos os zeros.

## Precedência matemática

O interpretador respeita a precedência dos operadores matemáticos. Parênteses permitem agrupar expressões.

```hurtip
create result = 10 + 5 * 2
create grouped_result = (10 + 5) * 2

view(result)
view(grouped_result)
```

## Operadores unários

São suportados os operadores unários positivos e negativos.

```hurtip
create negative = -10
create positive = +10

view(negative)
view(positive)
```

### Operadores unários com valores especiais

O operador unário positivo preserva o valor numérico.
O operador unário negativo inverte o sinal de valores finitos,
infinitos e zeros com sinal.

Quando aplicados a NaN, ambos produzem NaN.

```hurtip
create infinity = 1 / 0
create nan = 0 / 0
create negativeZero = -1 * 0

view(+infinity)
view(-infinity)
view(+nan)
view(-nan)
view(+negativeZero)
view(-negativeZero)
```

Exemplo de saída:

```text
inf
-inf
nan
nan
-0
0
```

NaN é exibido como `nan`, independentemente do seu
sinal interno.

## Operador de incremento

O operador prefixado `++` permite incrementar uma variável numérica
em uma unidade e retorna o valor atualizado.

A sintaxe suportada é `++variavel`. O incremento pós-fixado
(`variavel++`) não é suportado atualmente.

```hurtip
create counter = 0

++counter

view(counter)
```

Resultado:

```text
1
```

### Incremento de valores especiais

O incremento adiciona uma unidade ao valor numérico armazenado
na variável.

Quando aplicado a NaN ou infinito, o resultado permanece NaN
ou infinito com o mesmo sinal, respectivamente.

O incremento de zero positivo ou negativo produz o valor `1`.

```hurtip
create infinity = 1 / 0
create negativeInfinity = -1 / 0
create nan = 0 / 0
create negativeZero = -1 * 0

++infinity
++negativeInfinity
++nan
++negativeZero

view(infinity)
view(negativeInfinity)
view(nan)
view(negativeZero)
```

Exemplo de saída:

```text
inf
-inf
nan
1
```

O operador de incremento continua exigindo uma variável numérica.

## Operadores de comparação

| Operador | Significado |
|---|---|
| `==` | Igual |
| `!=` | Diferente |
| `>` | Maior que |
| `<` | Menor que |
| `>=` | Maior ou igual |
| `<=` | Menor ou igual |

As comparações produzem valores booleanos.

### Comparações com NaN

NaN possui um comportamento específico nas comparações numéricas.

- NaN não é igual a nenhum valor, incluindo ele próprio.
- A comparação de desigualdade com NaN retorna `true`.
- Comparações de ordem envolvendo NaN retornam `false`.

```hurtip
create nan = 0 / 0

view(nan == nan)
view(nan != nan)
view(nan > 0)
view(nan < 0)
view(nan >= 0)
view(nan <= 0)
```

Resultado:

```text
false
true
false
false
false
false
```

Esse comportamento permite identificar NaN comparando um valor
com ele próprio.

```hurtip
create value = 0 / 0

if (value != value) {
    view("NaN detected")
}
```

### Comparações com infinito

O infinito positivo é maior que qualquer número finito.
O infinito negativo é menor que qualquer número finito.

Infinitos com o mesmo sinal são considerados iguais.

```hurtip
create infinity = 1 / 0
create negativeInfinity = -1 / 0

view(infinity > 1000)
view(negativeInfinity < -1000)
view(infinity == infinity)
view(negativeInfinity == negativeInfinity)
view(infinity == negativeInfinity)
view(infinity > negativeInfinity)
```

Resultado:

```text
true
true
true
true
false
true
```

### Comparações com zeros de sinais diferentes

Embora o zero positivo e o zero negativo possuam representações
distintas, ambos são considerados iguais nas comparações numéricas.

```hurtip
create positiveZero = 0
create negativeZero = -1 * 0

view(positiveZero == negativeZero)
view(positiveZero != negativeZero)
view(positiveZero > negativeZero)
view(positiveZero < negativeZero)
view(positiveZero >= negativeZero)
view(positiveZero <= negativeZero)
```

Resultado:

```text
true
false
false
false
true
true
```

A igualdade entre zeros não elimina a diferença de sinal em
operações aritméticas, como a divisão.

## Operadores lógicos

| Operador | Significado |
|---|---|
| `and` | E lógico |
| `or` | OU lógico |
| `not` | Negação lógica |

Exemplo:

```hurtip
view(true and true)
view(true and false)

view(false or true)
view(false or false)

view(not true)
view(not false)
```

## Precedência lógica

O interpretador considera a precedência entre os operadores lógicos e permite agrupamento com parênteses.

```hurtip
view(true or false and false)
view((true or false) and false)
view(not false and true)
```

## Curto-circuito

Os operadores `and` e `or` possuem avaliação de curto-circuito.

A segunda parte de uma expressão pode não ser avaliada quando o resultado já pode ser determinado pela primeira parte.

```hurtip
view(false and missing == 1)
view(true or missing == 1)
```

Nesses exemplos, a variável `missing` não precisa ser avaliada.

## Documentação relacionada

- [Bibliotecas nativas](native-libraries.md)
- [Variáveis e valores](variables-and-values.md)
- [Referência da linguagem](../language-reference.md)
- [Diagnósticos](../diagnostics.md)
