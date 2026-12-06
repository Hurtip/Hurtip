# 02 — Vamos criar algo?

Na etapa anterior, executamos nosso primeiro código em Hurtip.

Mas o que podemos fazer além de exibir mensagens no terminal?

Podemos criar jogos, ferramentas, automatizar tarefas e resolver problemas.

Vamos experimentar?

## Algumas linhas, várias possibilidades

Observe:

```hurtip
view("Estou aprendendo programação")
view("Este é meu primeiro programa")
view("O que posso criar com isso?")
```

A função `view()` exibe informações no terminal.

As mensagens aparecem na mesma ordem em que foram escritas, pois o computador
está seguindo uma sequência de instruções.

Experimente modificar essa ordem. Antes de executar, tente prever o resultado.

## Como podemos guardar informações?

Podemos utilizar variáveis para armazenar informações e acessá-las em diferentes
partes do programa.

```hurtip
create name = "Maria"
create age = 25

view("Nome:", name)
view("Idade:", age)
```

| Elemento  | Responsabilidade       |
| --------- | ---------------------- |
| `create`  | Cria uma variável.     |
| `name`    | Nome da variável.      |
| `=`       | Atribui um valor.      |
| `"Maria"` | Informação armazenada. |
| `view()`  | Exibe informações.     |

Cada linguagem possui sua própria maneira de declarar variáveis.

| Linguagem  | Exemplo           |
| ---------- | ----------------- |
| Python     | `age = 25`        |
| JavaScript | `let age = 25;`   |
| C++        | `int age = 25;`   |
| Hurtip     | `create age = 25` |

Utilizamos nomes em inglês por ser uma convenção comum na programação, mas você
também pode utilizar nomes em português.

O importante é escolher nomes claros e manter a consistência.

Experimente substituir as informações pelas suas.

## Nem toda informação é igual

Podemos armazenar diferentes tipos de valores:

```hurtip
create name = "Maria"
create age = 25
create temperature = 23.5
create isActive = true
```

| Tipo     | Exemplo           | Utilização              |
| -------- | ----------------- | ----------------------- |
| Texto    | `"Maria"`         | Nomes e mensagens.      |
| Número   | `25` ou `23.5`    | Quantidades e cálculos. |
| Booleano | `true` ou `false` | Verdadeiro ou falso.    |

Observe que os textos estão entre aspas, enquanto os números e booleanos não.

Experimente:

```hurtip
view(10 + 5)
view("10" + "5")
```

Os resultados foram iguais?

Investigue o que aconteceu.

## Podemos fazer cálculos?

A Hurtip permite realizar operações matemáticas utilizando operadores.

```hurtip
create a = 10
create b = 5

view(a + b)
view(a - b)
view(a * b)
view(a / b)
```

| Operador | Operação      | Resultado |
| -------- | ------------- | --------: |
| `+`      | Adição        |        15 |
| `-`      | Subtração     |         5 |
| `*`      | Multiplicação |        50 |
| `/`      | Divisão       |         2 |

Também podemos armazenar o resultado de um cálculo:

```hurtip
create price = 20
create quantity = 3

create total = price * quantity

view("Total:", total)
```

Resultado esperado:

```text
Total: 60
```

Experimente calcular o preço de cinco produtos que custam 12 reais cada.

## E se o programa conversasse com você?

Podemos receber informações durante a execução utilizando `read()`.

```hurtip
create name = read("Qual é seu nome? ")
create city = read("Onde você mora? ")

view("Nome:", name)
view("Cidade:", city)
```

O programa aguarda que você digite uma informação e pressione Enter.

| Função   | Responsabilidade    |
| -------- | ------------------- |
| `read()` | Recebe informações. |
| `view()` | Exibe informações.  |

A função `read()` retorna texto, mesmo quando digitamos um número. Para realizar
cálculos com esse valor, precisamos convertê-lo para um número.

Que outras perguntas você poderia adicionar?

[Explore entrada, processamento e saída](logic/03-input-process-output.md).

## Como um programa toma decisões?

Imagine um jogo que precisa verificar se uma resposta está correta.

```hurtip
create answer = read("Quanto é 5 + 5? ")

if (answer == "10") {
    view("Resposta correta!")
} else {
    view("Tente novamente!")
}
```

Estamos utilizando uma estrutura condicional.

| Elemento | Responsabilidade                   |
| -------- | ---------------------------------- |
| `if`     | Verifica uma condição.             |
| `==`     | Compara dois valores.              |
| `else`   | Executa quando a condição é falsa. |

Comparamos a resposta com `"10"` entre aspas porque `read()` retorna texto.

Experimente fornecer respostas diferentes e observe o comportamento.

[Explore como um programa toma decisões](logic/04-decisions.md).

## Precisamos escrever a mesma coisa várias vezes?

Imagine que precisamos exibir mil números.

Em vez de escrever uma instrução para cada número, podemos utilizar uma
estrutura de repetição, também conhecida como loop.

```hurtip
create counter = 1

while (counter <= 5) {
    view(counter)
    counter = counter + 1
}
```

Resultado esperado:

```text
1
2
3
4
5
```

O `while` repete as instruções enquanto sua condição for verdadeira.

A cada repetição, adicionamos uma unidade ao contador. Quando ele ultrapassa 5,
a repetição termina.

Experimente alterar o limite, o valor inicial ou a quantidade adicionada.

Se a condição nunca deixar de ser verdadeira, o programa poderá executar
indefinidamente. No terminal, você pode interrompê-lo com `Ctrl+C`.

[Explore padrões e repetições](logic/06-repetition.md).

## E quando nosso código começa a crescer?

Podemos organizar instruções em funções e reutilizá-las sempre que necessário.

```hurtip
function greet(name) {
    view("Olá,", name)
}

greet("Maria")
greet("Pedro")
```

Resultado esperado:

```text
Olá, Maria
Olá, Pedro
```

Também podemos criar funções que devolvem resultados:

```hurtip
function sum(a, b) {
    return a + b
}

create result = sum(10, 5)

view(result)
```

Resultado esperado:

```text
15
```

| Elemento   | Responsabilidade                |
| ---------- | ------------------------------- |
| `function` | Declara uma função.             |
| `sum`      | Nome da função.                 |
| `a, b`     | Parâmetros que recebem valores. |
| `return`   | Devolve um resultado.           |

Experimente modificar a função para realizar uma multiplicação.

## E se dividirmos o problema?

Imagine uma ferramenta que calcula o preço total de uma compra.

Podemos dividir o problema em três responsabilidades:

```text
Obter informações
        |
Calcular o total
        |
Apresentar o resultado
```

Em Hurtip:

```hurtip
function calculateTotal(price, quantity) {
    return price * quantity
}

function showResult(total) {
    view("Valor total:", total)
}

create price = 15
create quantity = 4

create total = calculateTotal(price, quantity)

showResult(total)
```

Resultado esperado:

```text
Valor total: 60
```

Uma função realiza o cálculo e outra apresenta o resultado.

Separar responsabilidades facilita a compreensão, a investigação de problemas e
a reutilização do código.

Mas não precisamos criar uma função para absolutamente tudo. A organização deve
facilitar nosso trabalho, não criar complexidade desnecessária.

[Explore a decomposição de problemas](logic/07-decomposition.md).

## Vamos criar nosso primeiro jogo?

Vamos reunir alguns dos conceitos que aprendemos em um jogo de perguntas e
respostas.

Nosso programa precisa:

1. Apresentar uma pergunta.
2. Receber uma resposta.
3. Verificar se está correta.
4. Atualizar a pontuação.
5. Exibir o resultado final.

Crie um arquivo chamado `quiz.hurtip`:

```hurtip
function ask(question, expected) {
    create answer = read(question)

    if (answer == expected) {
        view("Resposta correta!")
        return 1
    } else {
        view("Resposta incorreta!")
        return 0
    }
}

create score = 0

view("Bem-vindo ao jogo de perguntas!")

score = score + ask("Quanto é 2 + 2? ", "4")
score = score + ask("Quanto é 5 * 3? ", "15")
score = score + ask("Quanto é 10 - 4? ", "6")

view("Pontuação final:", score)
```

Execute a partir do diretório da Hurtip:

```bash
./build/hurtip quiz.hurtip
```

Se o arquivo estiver em outro diretório, ajuste o caminho.

### Como nosso jogo funciona?

| Elemento      | Responsabilidade                      |
| ------------- | ------------------------------------- |
| `ask()`       | Apresenta e verifica uma pergunta.    |
| `read()`      | Recebe a resposta.                    |
| `if` e `else` | Verificam se a resposta está correta. |
| `return`      | Devolve a pontuação da pergunta.      |
| `score`       | Armazena os pontos acumulados.        |
| `view()`      | Exibe mensagens e resultados.         |

Agora jogue e observe o comportamento do programa.

Não precisa compreender tudo de primeira. Volte aos exemplos anteriores e
investigue cada parte.

## Agora o projeto é seu

O que você gostaria de modificar?

- Adicionar perguntas sobre um assunto que conhece.
- Alterar o sistema de pontuação.
- Criar níveis de dificuldade.
- Exibir mensagens diferentes conforme o resultado.

Antes de escrever código, pense sobre quais partes precisam mudar e quais
informações serão necessárias.

Não precisa encontrar todas as respostas sozinho. O importante é participar das
decisões.

## Onde a IA entra nisso?

Você pode utilizar a inteligência artificial para compreender o código e
explorar novas funcionalidades.

Experimente perguntar:

> Estou aprendendo programação com a Hurtip. Explique este código utilizando
> exemplos simples que eu possa executar e modificar.

Se quiser desenvolver uma funcionalidade:

> Ajude-me a identificar quais partes do programa precisam mudar. Quero
> desenvolver uma parte de cada vez e compreender as decisões.

Forneça a [documentação da Hurtip](../language-reference.md) para que a IA
conheça os recursos disponíveis.

A IA também pode cometer erros. Questione suas sugestões, execute o código e
observe os resultados.

Vamos explorar isso com mais detalhes na próxima etapa.

## Ainda não sabe o que criar?

| Projeto               | O que podemos explorar? |
| --------------------- | ----------------------- |
| Calculadora           | Operações matemáticas.  |
| Jogo de perguntas     | Condições e funções.    |
| Tabuada               | Repetições e cálculos.  |
| Conversor de medidas  | Funções e operações.    |
| Gerador de mensagens  | Textos e variáveis.     |
| Controle de pontuação | Variáveis e condições.  |

Você também pode utilizar seus conhecimentos em música, eletrônica, matemática,
design ou outras áreas para imaginar novos projetos.

Não precisa ter uma grande ideia. Um problema do cotidiano pode ser um ótimo
começo.

[Explore os desafios de raciocínio lógico](logic/09-challenges.md).

## O que aprendemos?

| Conceito         | O que permite fazer?                 |
| ---------------- | ------------------------------------ |
| Variáveis        | Armazenar informações.               |
| Tipos de valores | Representar diferentes informações.  |
| Operadores       | Realizar cálculos e comparações.     |
| Entrada e saída  | Interagir com o usuário.             |
| Condições        | Tomar decisões.                      |
| Repetições       | Repetir instruções.                  |
| Funções          | Organizar e reutilizar código.       |
| Decomposição     | Dividir problemas em partes menores. |

Mais importante do que memorizar instruções é compreender como podemos
combiná-las para resolver problemas.

Esses conceitos também estão presentes em outras linguagens de programação.

## Quer explorar mais?

- [Lógica de programação](logic/README.md).
- [Referência da linguagem](../language-reference.md).
- [Recursos implementados](../features.md).
- [Entrada e saída de dados](../features/console-io.md).
- [Sistema de módulos e bibliotecas](../modules.md).

Não precisa esperar até saber tudo para começar.

Experimente, desenvolva suas ideias e compartilhe suas descobertas com a
comunidade.

---

**Explore. Questione. Experimente. Construa. Compartilhe.**

**Etapa anterior:** [Por onde começar?](01-getting-started.md).

**Próxima etapa:** [Aprendendo e criando com IA](03-learning-with-ai.md).

[Voltar ao guia de aprendizado](README.md).
