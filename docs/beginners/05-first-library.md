# 05 — Criando código reutilizável

Imagine que você desenvolveu uma função para resolver um problema.

Algum tempo depois, começou outro projeto e percebeu que precisava resolver
exatamente o mesmo problema.

Precisamos escrever tudo novamente?

E se pudéssemos reutilizar esse código e permitir que outras pessoas também o
utilizassem?

É aqui que começamos a explorar o desenvolvimento de bibliotecas.

## Uma biblioteca pode começar com uma função

Observe:

```hurtip
function doubleValue(value) {
    return value * 2
}

view(doubleValue(10))
```

Resultado esperado:

```text
20
```

Essa função possui uma responsabilidade: calcular o dobro de um número.

Podemos separá-la em outro arquivo e utilizá-la em diferentes programas.

Essa ideia está relacionada à
[decomposição de problemas](logic/07-decomposition.md).

## Vamos organizar nosso projeto?

Crie uma pasta chamada `my-library` dentro do diretório da Hurtip.

Utilizando o terminal:

```bash
mkdir -p my-library

touch my-library/numbers.hurtip
touch my-library/main.hurtip
```

Nossa estrutura será:

```text
my-library/
├── numbers.hurtip
└── main.hurtip
```

| Arquivo          | Responsabilidade                 |
| ---------------- | -------------------------------- |
| `numbers.hurtip` | Armazenar funções reutilizáveis. |
| `main.hurtip`    | Utilizar essas funções.          |

## Nosso primeiro módulo

No arquivo `numbers.hurtip`, escreva:

```hurtip
function doubleValue(value) {
    return value * 2
}
```

Agora, no arquivo `main.hurtip`:

```hurtip
load "numbers.hurtip" as numbers

view(numbers.doubleValue(10))
```

Execute a partir do diretório da Hurtip:

```bash
./build/hurtip my-library/main.hurtip
```

Resultado esperado:

```text
20
```

A função está em outro arquivo, mas conseguimos utilizá-la normalmente.

Acabamos de carregar um módulo escrito em Hurtip.

## Como funciona o carregamento de módulos?

Observe a instrução:

```hurtip
load "numbers.hurtip" as numbers
```

| Elemento           | Responsabilidade                               |
| ------------------ | ---------------------------------------------- |
| `load`             | Carrega um arquivo Hurtip.                     |
| `"numbers.hurtip"` | Identifica o arquivo.                          |
| `as`               | Permite definir um nome para acessar o módulo. |
| `numbers`          | Nome escolhido para o módulo.                  |

Esse nome também é conhecido como alias.

Podemos escolher outro nome:

```hurtip
load "numbers.hurtip" as n

view(n.doubleValue(10))
```

O arquivo continua sendo o mesmo. Apenas mudamos a maneira de acessá-lo.

## Vamos expandir nossa biblioteca?

Adicione outras funções ao arquivo `numbers.hurtip`:

```hurtip
function doubleValue(value) {
    return value * 2
}

function tripleValue(value) {
    return value * 3
}

function square(value) {
    return value * value
}
```

Agora podemos utilizá-las em `main.hurtip`:

```hurtip
load "numbers.hurtip" as numbers

view(numbers.doubleValue(5))
view(numbers.tripleValue(5))
view(numbers.square(5))
```

Resultado esperado:

```text
10
15
25
```

Cada função possui uma responsabilidade e pode ser utilizada sem que precisemos
escrever novamente sua implementação.

Que outras operações você gostaria de adicionar?

## Escreva código que outras pessoas possam compreender

Compare estas duas funções:

```hurtip
function x(a) {
    return a * a
}
```

```hurtip
function square(value) {
    return value * value
}
```

Ambas realizam a mesma operação, mas a segunda apresenta sua responsabilidade
com mais clareza.

Na trilha de lógica de programação, utilizamos nomes em português para facilitar
o aprendizado. Aqui, começamos a utilizar nomes em inglês, uma convenção comum
no desenvolvimento de software.

O importante é escolher nomes claros e manter a consistência do projeto.

Não escrevemos código apenas para o computador. Outras pessoas poderão ler,
utilizar e modificar aquilo que construímos.

## Separe responsabilidades

Imagine uma função que calcula o total de uma compra:

```hurtip
function calculateTotal(price, quantity) {
    view("Total:", price * quantity)
}
```

Ela calcula e exibe o resultado.

Mas e se outro programa precisar utilizar esse valor em outro cálculo?

Podemos retornar o resultado:

```hurtip
function calculateTotal(price, quantity) {
    return price * quantity
}

create total = calculateTotal(20, 3)

view("Total:", total)
view("Desconto:", total * 0.10)
```

Resultado esperado:

```text
Total: 60
Desconto: 6
```

| Instrução | Responsabilidade                                |
| --------- | ----------------------------------------------- |
| `return`  | Devolve um resultado para quem chamou a função. |
| `view()`  | Exibe informações no terminal.                  |

Separar o cálculo da apresentação permite reutilizar a função em diferentes
situações.

## Bibliotecas nativas da Hurtip

Além dos módulos escritos em Hurtip, podemos utilizar bibliotecas nativas
disponíveis na linguagem.

Experimente:

```hurtip
import "math" as math

view(math.sum(10, 5))
```

Resultado esperado:

```text
15
```

Qual é a diferença?

| Instrução | Utilização                                            |
| --------- | ----------------------------------------------------- |
| `load`    | Carrega arquivos escritos em Hurtip.                  |
| `import`  | Importa bibliotecas nativas disponíveis na linguagem. |

Não precisamos modificar o interpretador para desenvolver nossa primeira
biblioteca.

Podemos começar utilizando a própria Hurtip.

[Conheça o sistema de módulos e bibliotecas](../modules.md).

## Como sabemos se nossa biblioteca funciona?

Nossa função `square()` calcula o quadrado de um número.

Mas será que funciona com números negativos, decimais e zero?

Crie um arquivo de testes:

```bash
touch my-library/tests.hurtip
```

Dentro dele, escreva:

```hurtip
load "numbers.hurtip" as numbers

function check(description, result, expected) {
    if (result == expected) {
        view("PASS:", description)
    } else {
        view("FAIL:", description)
        view("Esperado:", expected)
        view("Recebido:", result)
    }
}

check("Número positivo", numbers.square(5), 25)
check("Zero", numbers.square(0), 0)
check("Número negativo", numbers.square(-3), 9)
check("Número decimal", numbers.square(2.5), 6.25)
```

Execute:

```bash
./build/hurtip my-library/tests.hurtip
```

Resultado esperado:

```text
PASS: Número positivo
PASS: Zero
PASS: Número negativo
PASS: Número decimal
```

Estamos comparando os resultados produzidos pela função com os resultados
esperados.

Essa não é uma ferramenta completa de testes automatizados, mas já nos permite
investigar o comportamento da biblioteca.

Experimente modificar temporariamente a função `square()` e executar os testes
novamente. Depois, restaure a implementação correta.

O que aconteceu?

[Explore como investigar erros e possibilidades](logic/08-logical-errors.md).

## Documente aquilo que você criou

Outra pessoa precisa compreender o propósito da sua biblioteca e como
utilizá-la.

Podemos reunir essas informações em um arquivo `README.md`.

Nossa estrutura ficará assim:

```text
my-library/
├── README.md
├── numbers.hurtip
├── main.hurtip
└── tests.hurtip
```

O README pode explicar:

- Qual problema a biblioteca resolve.
- Quais funções estão disponíveis.
- Como utilizar essas funções.
- Como executar os testes.
- Quais limitações são conhecidas.

Não precisa escrever uma documentação enorme. Comece
