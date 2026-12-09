# Variáveis e valores

Esta seção apresenta o sistema de variáveis e os tipos de valores utilizados pelo runtime da Hurtip.

## Variáveis

A palavra-chave `create` é utilizada para declarar variáveis.

```hurtip
create name = "Hurtip"
create age = 24
create is_active = true
```

Também é possível atualizar o valor de uma variável já declarada.

```hurtip
create counter = 0

counter = counter + 1
counter = counter + 1

view(counter)
```

## Tipos suportados

| Tipo | Exemplo | Representação interna |
|---|---|---|
| Texto | `"Hurtip"` | `std::string` |
| Número | `24` ou `1.5` | `double` |
| Booleano | `true` | `bool` |
| Array | `[10, 20, 30]` | `std::shared_ptr<ArrayValue>` |

Os valores são armazenados utilizando `std::variant`.

```cpp
using RuntimeValue = std::variant<
    std::string,
    double,
    bool,
    std::shared_ptr<ArrayValue>
>;
```

Os arrays utilizam uma estrutura própria chamada `ArrayValue`, que armazena uma coleção de valores `RuntimeValue`.

Isso permite representar arrays com diferentes tipos de elementos e arrays aninhados.

Para mais detalhes, consulte [Arrays](../arrays.md).

## Representação numérica

O runtime utiliza `double` para representar números.

O Lexer reconhece números inteiros, decimais e em notação científica, como:

```hurtip
create integer = 10
create decimal = 1.5
create scientific = 1e+1
create large = 3.848192e+12
```

### Valores numéricos especiais

Além dos números finitos, o tipo `double` permite representar
valores numéricos especiais conforme o padrão IEEE 754.

| Valor | Significado | Exemplo de produção |
|---|---|---|
| NaN | Resultado numérico indefinido | `0 / 0` |
| Infinito positivo | Valor infinito positivo | `1 / 0` |
| Infinito negativo | Valor infinito negativo | `-1 / 0` |
| Zero positivo | Zero com sinal positivo | `0` |
| Zero negativo | Zero com sinal negativo | `-1 * 0` |

Esses valores pertencem ao tipo numérico e podem ser armazenados
em variáveis, utilizados em expressões e passados como argumentos
para funções que aceitam números.

NaN e infinito não são palavras reservadas ou literais específicos
da linguagem. Eles podem ser produzidos durante a execução.

```hurtip
create infinity = 1 / 0
create negativeInfinity = -1 / 0
create nan = 0 / 0
create negativeZero = -1 * 0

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
-0
```

A Hurtip define uma representação textual padronizada
para esses valores especiais, independentemente da
formatação utilizada pela biblioteca padrão do sistema.

### Padronização da saída numérica

A representação textual dos valores numéricos é centralizada
na função interna `formatNumber()`.

| Valor | Representação textual |
|---|---|
| NaN | `nan` |
| Infinito positivo | `inf` |
| Infinito negativo | `-inf` |
| Zero positivo | `0` |
| Zero negativo | `-0` |

O sinal de NaN não é exibido. Essa decisão afeta somente
a representação textual, sem modificar o valor interno.

Números finitos são exibidos utilizando `max_digits10`,
preservando a precisão necessária para sua representação.

A formatação utiliza a configuração regional clássica,
mantendo o ponto como separador decimal.

As mesmas regras são aplicadas aos elementos de arrays,
inclusive arrays aninhados.

### Armazenamento e atribuição

Valores numéricos especiais seguem as mesmas regras de armazenamento
e atribuição dos demais valores numéricos.

```hurtip
create value = 10

value = 1 / 0
view(value)

value = 0 / 0
view(value)

value = -1 * 0
view(value)

value = 42
view(value)
```

Exemplo de saída:

```text
inf
nan
-0
42
```

A atribuição de um valor numérico especial não altera o tipo
numérico utilizado internamente pelo runtime.

### Zeros com sinal

O zero positivo e o zero negativo são considerados iguais nas
comparações numéricas, mas seus sinais podem influenciar o
resultado de operações matemáticas.

```hurtip
create positiveZero = 0
create negativeZero = -1 * 0

view(positiveZero == negativeZero)
view(1 / positiveZero)
view(1 / negativeZero)
```

Resultado:

```text
true
inf
-inf
```

### Precisão e limites numéricos

A representação em ponto flutuante possui precisão e intervalo
finitos. Nem todos os números decimais podem ser representados
exatamente em formato binário.

Em plataformas que utilizam o formato IEEE 754 binary64 para
`double`, os principais limites são:

| Característica | Valor aproximado |
|---|---|
| Tamanho da representação | 64 bits |
| Precisão decimal garantida | 15 dígitos significativos |
| Dígitos para conversão sem perda do valor original | 17 dígitos significativos |
| Maior número finito positivo | 1.7976931348623157e308 |
| Menor número positivo normal | 2.2250738585072014e-308 |
| Menor número positivo subnormal | 4.9406564584124654e-324 |

Operações que excedem o intervalo representável podem produzir
infinito. Resultados muito pequenos podem produzir valores
subnormais ou ser arredondados para zero.

```hurtip
create large = 1e308
create small = 1e-308

view(large * 10)
view(small / 1e308)
view(0.1 + 0.2)
```

Exemplo de saída:

```text
inf
0
0.30000000000000004
```

Essas características são inerentes à representação de ponto
flutuante e não correspondem, por si só, a erros de execução.

Para detalhes sobre operações e comparações envolvendo valores
especiais, consulte [Operadores e expressões](operators-and-expressions.md).

## Entrada e saída de valores

A função nativa `view()` permite exibir valores no terminal.

```hurtip
view("Hello, Hurtip!")

create language = "Hurtip"
create version = 1

view(language)
view(version)
```

Também aceita múltiplos argumentos.

```hurtip
view("Language:", "Hurtip", "Version:", 1)
```

A função `write()` utiliza a mesma formatação de valores,
mas não adiciona automaticamente uma quebra de linha.

    write("Language: ")
    view(language)

### Entrada de valores

A função interna `read()` recebe uma linha de texto pela
entrada padrão.

    create name = read("Digite seu nome: ")
    view(name)

Em caso de sucesso, o valor retornado é uma string, mesmo quando a entrada
contém uma representação numérica.

A conversão para número pode ser realizada explicitamente
por meio da biblioteca `string`.

    import "string"

    create input = read("Digite um numero: ")
    create number = string.toNumber(input)

    view(number * 2)

Não ocorre conversão automática dos valores recebidos.

Para mais detalhes, consulte
[Entrada e saída de dados](console-io.md).

## Comentários

Comentários de linha podem ser escritos utilizando `//`.

```hurtip
// Este é um comentário

create age = 24 // Comentário na mesma linha

view(age)
```

Os comentários são ignorados durante a execução.

## Documentação relacionada

- [Arrays](../arrays.md)
- [Referência da linguagem](../language-reference.md)
- [Arquitetura](../architecture.md)
