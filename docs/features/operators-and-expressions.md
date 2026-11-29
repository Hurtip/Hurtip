# Operadores e expressões

A Hurtip oferece operadores aritméticos, de comparação e lógicos, além de suporte a expressões compostas.

## Operadores aritméticos

| Operador | Operação | Exemplo |
|---|---|---|
| `+` | Adição | `10 + 5` |
| `-` | Subtração | `10 - 5` |
| `*` | Multiplicação | `10 * 5` |
| `/` | Divisão | `10 / 5` |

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

## Operador de incremento

O operador `++` permite incrementar uma variável numérica em uma unidade.

```hurtip
create counter = 0

counter++

view(counter)
```

Resultado:

```text
1
```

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

- [Referência da linguagem](../language-reference.md)
- [Diagnósticos](../diagnostics.md)
