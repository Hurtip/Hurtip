# Referência da linguagem

Este documento apresenta os recursos fundamentais da sintaxe da Hurtip.

## Variáveis

A palavra-chave `create` é utilizada para declarar variáveis:

```hurtip
create name = "Hurtip"
create age = 24
create is_active = true
```

As variáveis podem armazenar valores e ser utilizadas em expressões, operações,
funções e decisões.

## Atribuição

É possível atualizar o valor de uma variável já declarada:

```hurtip
create counter = 0

counter = counter + 1
counter = counter + 1

view(counter)
```

## Entrada e saída de dados

### Função view()

A função nativa `view()` exibe valores no terminal:

```hurtip
view("Hello, Hurtip!")

create language = "Hurtip"
create version = 1

view(language)
view(version)
view("Language:", language, "Version:", version)
```

A função `view()` aceita zero ou múltiplos argumentos, separa os
valores por espaços e adiciona uma quebra de linha ao final.

### Função write()

A função interna `write()` exibe valores sem adicionar automaticamente
uma quebra de linha.

    write("Hello, ")
    write("Hurtip!")

Aceita zero ou múltiplos argumentos, utiliza a mesma formatação do
`view()` e realiza o flush da saída.

Ambas as funções retornam uma string vazia.

### Função read()

A função interna `read()` permite receber uma linha pela entrada padrão.

    create name = read("Digite seu nome: ")
    view("Olá,", name)

Aceita zero ou um argumento opcional como mensagem e retorna
uma string em caso de sucesso, preservando os espaços da entrada.

A leitura é síncrona e bloqueante. Argumentos em excesso ou falhas
de leitura, incluindo EOF sem dados, geram erros de execução.

As três funções estão disponíveis sem importação e respeitam as
regras de Function Shadowing.

Para mais detalhes, consulte
[Entrada e saída de dados](features/console-io.md).

## Tipos suportados

| Tipo     | Exemplo               | Representação interna         |
| -------- | --------------------- | ----------------------------- |
| Texto    | `"Hurtip"`            | `std::string`                 |
| Número   | `24`, `1.5` ou `1e+3` | `double`                      |
| Booleano | `true`                | `bool`                        |
| Array    | `[10, 20, 30]`        | `std::shared_ptr<ArrayValue>` |

Os valores são armazenados utilizando `std::variant`. Os arrays utilizam uma
estrutura própria chamada `ArrayValue`, que armazena uma coleção de valores
`RuntimeValue`.

O runtime utiliza `double` para representar números. O Lexer reconhece números
inteiros, decimais e valores escritos em notação científica.

### Valores numéricos especiais

O tipo numérico também representa NaN, infinito positivo, infinito
negativo e zeros com sinal.

Esses valores podem ser produzidos durante a execução, armazenados
em variáveis e utilizados em expressões e funções numéricas.

NaN e infinito não constituem tipos independentes nem palavras
reservadas da linguagem.

Para detalhes sobre representação, precisão e limites numéricos,
consulte [Variáveis e valores](features/variables-and-values.md).

## Comentários

Comentários de linha começam com `//`:

```hurtip
// Este é um comentário

create age = 24 // Comentário na mesma linha

view(age)
```

Os comentários são ignorados durante a execução.

## Operadores aritméticos

| Operador | Operação      |
| -------- | ------------- |
| `+`      | Adição        |
| `-`      | Subtração     |
| `*`      | Multiplicação |
| `/`      | Divisão       |

Exemplo:

```hurtip
create sum = 10 + 5
create subtraction = 10 - 5
create multiplication = 10 * 5
create division = 10 / 5

view(sum)
view(subtraction)
view(multiplication)
view(division)
```

A precedência matemática é respeitada. Parênteses podem ser utilizados para
agrupar expressões.

```hurtip
create result = 10 + 5 * 2
create grouped_result = (10 + 5) * 2
```

A Hurtip também possui operadores unários positivos e negativos:

```hurtip
create negative = -10
create positive = +10
```

### Comportamento numérico

As operações aritméticas entre números seguem a semântica de
ponto flutuante IEEE 754 nas plataformas compatíveis.

A divisão por zero pode produzir infinito ou NaN sem interromper
a execução do programa.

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

Operações com tipos incompatíveis continuam gerando erros de
execução.

Para detalhes sobre valores especiais e operações matemáticas,
consulte [Operadores e expressões](features/operators-and-expressions.md)
e [Bibliotecas nativas](features/native-libraries.md).

### Notação científica

A Hurtip permite representar valores numéricos utilizando notação científica.

A letra `e` ou `E` indica o expoente de base 10. O expoente pode ser positivo ou
negativo.

```hurtip
view(1e+1)
view(1E-2)
view(1e-250)
view(3.848192e+12)
```

Também são aceitos expoentes sem sinal explícito:

```hurtip
view(1e3)
view(2.5E4)
```

A notação científica é reconhecida diretamente pelo Lexer. Durante a
interpretação, os valores são convertidos para `double` utilizando o parser
numérico compartilhado da Hurtip.

Expoentes com formato inválido são rejeitados. Literais numéricos
fora do intervalo aceito pelo parser numérico geram erros de conversão.

Essa validação ocorre durante a conversão de literais e não deve
ser confundida com resultados de operações aritméticas, que podem
produzir infinito, NaN, valores subnormais ou zero.

### Operador de incremento

O operador prefixado `++` incrementa uma variável numérica em uma
unidade e retorna o valor atualizado.

A sintaxe suportada é `++variavel`. O incremento pós-fixado
(`variavel++`) não é suportado atualmente.

O incremento de NaN ou infinito preserva esses valores, enquanto
o incremento de zero positivo ou negativo produz `1`.

```hurtip
create counter = 0
++counter
view(counter)
```

Resultado: `1`

## Operadores de comparação

| Operador | Significado    |
| -------- | -------------- |
| `==`     | Igual          |
| `!=`     | Diferente      |
| `>`      | Maior que      |
| `<`      | Menor que      |
| `>=`     | Maior ou igual |
| `<=`     | Menor ou igual |

As comparações produzem valores booleanos.

### Comparações com valores numéricos especiais

Nas comparações numéricas:

- NaN não é igual a nenhum valor, incluindo ele próprio.
- A desigualdade envolvendo NaN retorna `true`.
- Comparações de ordem envolvendo NaN retornam `false`.
- O infinito positivo é maior que qualquer número finito.
- O infinito negativo é menor que qualquer número finito.
- Infinitos com o mesmo sinal são considerados iguais.
- Zero positivo e zero negativo são considerados iguais.

```hurtip
create nan = 0 / 0
create infinity = 1 / 0
create negativeZero = -1 * 0

view(nan == nan)
view(nan != nan)
view(infinity > 100)
view(negativeZero == 0)
```

Resultado:

```text
false
true
true
true
```

Para mais detalhes, consulte
[Operadores e expressões](features/operators-and-expressions.md).

## Operadores lógicos

| Operador | Significado    |
| -------- | -------------- |
| `and`    | E lógico       |
| `or`     | OU lógico      |
| `not`    | Negação lógica |

Exemplo:

```hurtip
view(true and true)
view(true or false)
view(not true)
```

O interpretador respeita a precedência lógica e permite agrupamento com
parênteses.

### Avaliação de curto-circuito

Os operadores `and` e `or` utilizam avaliação de curto-circuito. A segunda parte
de uma expressão pode não ser avaliada quando o resultado já pode ser
determinado pela primeira parte.

```hurtip
view(false and missing == 1)
view(true or missing == 1)
```

## Estruturas condicionais

A estrutura `if` executa instruções dependendo de uma condição:

```hurtip
create age = 24

if (age >= 18) {
    view("Maior de idade")
} else {
    view("Menor de idade")
}
```

Também é possível utilizar decisões aninhadas e `if` sem `else`.

## Blocos de código

As instruções podem ser agrupadas utilizando chaves `{}`:

```hurtip
if (true)
{
    view("Bloco executado")
}
```

Cada bloco possui seu próprio ambiente de variáveis.

## Loops

O `while` executa um bloco enquanto sua condição permanecer verdadeira:

```hurtip
create counter = 0

while (counter < 5) {
    view(counter)
    counter = counter + 1
}
```

### Loop `for`

O `for` permite executar repetições com inicialização, condição e incremento
definidos em seu cabeçalho.

```hurtip
for (create i = 0; i < 5; ++i) {
    view(i)
}
```

### Break e continue

`break` encerra o loop em que está inserido.

`continue` interrompe a repetição atual e passa para a próxima iteração.

A Hurtip também permite loops aninhados.

## Funções

A palavra-chave `function` declara uma função:

```hurtip
function greet()
{
    view("Hello, Hurtip!")
}

greet()
```

### Parâmetros e retorno

```hurtip
function sum(a, b)
{
    return a + b
}

view(sum(10, 20))
```

A instrução `return` devolve um resultado para quem chamou a função.

### Recursividade

Uma função pode chamar a si mesma:

```hurtip
function factorial(n)
{
    if (n <= 1) {
        return 1
    }

    return n * factorial(n - 1)
}

view(factorial(5))
```

Resultado:

```text
120
```

### Resolução de funções (Function Shadowing)

A Hurtip permite que funções personalizadas ocultem funções internas
de mesmo nome.

Chamadas não qualificadas seguem esta ordem de resolução:

1. Funções do namespace atual.
2. Funções globais.
3. Funções internas da linguagem.
4. Erro de função não encontrada.

Erros de argumentos ou de execução não provocam fallback.

Declarações duplicadas no mesmo registro continuam sendo rejeitadas.

Chamadas qualificadas preservam suas regras de resolução.

As funções tornam-se disponíveis conforme suas declarações são
executadas, sem hoisting.

Não existe um mecanismo explícito para acessar funções internas
ocultadas.

O shadowing de funções não altera o escopo das variáveis.

## Escopos

A Hurtip utiliza ambientes para armazenar variáveis e controlar sua
visibilidade.

Atualmente, o sistema oferece:

- Ambiente global.
- Ambientes locais de funções.
- Ambientes próprios para blocos.
- Busca de variáveis nos ambientes ancestrais.
- Atualização de variáveis existentes em ambientes superiores.
- Restauração do ambiente anterior após a execução de blocos.
- Isolamento de variáveis locais entre chamadas de funções.
- Ambientes persistentes associados aos módulos carregados.

Exemplo:

```hurtip
create number = 10

if (true) {
    create number = 20
    view(number)
}

view(number)
```

Resultado:

```text
20
10
```

### Limitações atuais

Closures e captura de ambientes léxicos ainda não foram implementados. O sistema
de escopos das funções também não oferece todos os recursos de um modelo lexical
completo.

## Recursos ainda não implementados

- Closures.
- Captura completa de ambientes léxicos.
- Métodos avançados para arrays.

Consulte [Arrays](arrays.md) para os recursos específicos de coleções e
[Sistema de módulos](modules.md) para carregamento de arquivos e bibliotecas.
