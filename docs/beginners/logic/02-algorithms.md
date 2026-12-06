# O que é um algoritmo?

Você já seguiu uma receita para preparar alguma coisa?

Mesmo sem perceber, provavelmente já utilizou algo muito próximo de um
algoritmo.

Imagine que você deseja preparar um bolo. Podemos organizar nossas instruções:

1. Separar os ingredientes.
2. Misturar os ingredientes.
3. Colocar a massa em uma forma.
4. Preaquecer o forno.
5. Colocar a forma no forno.
6. Aguardar o tempo necessário.
7. Verificar se o bolo está pronto.
8. Retirar o bolo do forno.

O que aconteceria se colocássemos a forma no forno antes de preparar a massa? E
se esquecêssemos algum ingrediente?

Na programação, a ordem das instruções também influencia o resultado.

## Afinal, o que é um algoritmo?

Um algoritmo (_algorithm_) é uma sequência organizada e finita de instruções
para resolver um problema ou realizar uma tarefa.

Não precisamos de um computador para desenvolver um algoritmo. Podemos utilizar
palavras, desenhos, diagramas ou outras formas de representar nossas ideias.

Na Hurtip, podemos representar uma sequência simples de instruções:

```hurtip
view("Separar os ingredientes")
view("Preparar a massa")
view("Colocar a massa na forma")
view("Preaquecer o forno")
view("Colocar a forma no forno")
```

A função `view()` apresenta informações no terminal.

Nesse exemplo, o programa apenas apresenta as instruções da receita. Ele não
prepara um bolo de verdade.

Experimente alterar a ordem das linhas e observe o resultado.

## O computador sabe o que estamos pensando?

Imagine que você precisa ensinar um robô a preparar um sanduíche.

Você simplesmente diz:

> Prepare um sanduíche para mim.

Se o robô ainda não conhece essa tarefa, precisaremos explicar o que deve fazer:

1. Pegar duas fatias de pão.
2. Colocar uma fatia sobre um prato.
3. Colocar uma fatia de queijo sobre o pão.
4. Colocar a segunda fatia de pão sobre o queijo.

Mas e se o pão tiver acabado?

Lembra da história do mercado?

Novamente, encontramos uma situação que não estava prevista em nossas
instruções.

Desenvolver um algoritmo também envolve investigar essas possibilidades.

## Representando nossas instruções

Podemos organizar nosso raciocínio sem utilizar uma linguagem de programação
específica.

```text
INÍCIO

    Procurar o pão

    SE houver pão
        Preparar o sanduíche
    SENÃO
        Informar que o pão acabou

FIM
```

Essa representação é conhecida como pseudocódigo (_pseudocode_).

Não existe uma sintaxe universal para escrevê-lo. Seu objetivo é facilitar a
organização e a compreensão das nossas instruções.

Na Hurtip, podemos representar esse mesmo raciocínio:

```hurtip
// Simular a disponibilidade do pão
create temPao = true

if (temPao) {
    view("Preparar o sanduíche")
} else {
    view("O pão acabou")
}
```

Não se preocupe em compreender todas essas instruções agora. Vamos explorá-las
nos próximos capítulos.

Observe apenas como uma informação pode determinar qual instrução será
executada.

## Um mesmo raciocínio, diferentes linguagens

Cada linguagem de programação possui sua própria sintaxe, ou seja, sua maneira
de escrever instruções.

Observe como podemos apresentar uma mensagem:

| Linguagem  | Instrução             |
| ---------- | --------------------- |
| Python     | `print("Olá")`        |
| JavaScript | `console.log("Olá")`  |
| C++        | `std::cout << "Olá";` |
| Hurtip     | `view("Olá")`         |

A maneira de escrever muda, mas nossa intenção continua sendo a mesma.

Durante nosso aprendizado, utilizaremos nomes de variáveis e comentários em
português, embora utilizar nomes em inglês seja uma convenção amplamente adotada
na programação.

O mais importante agora é compreender o raciocínio por trás das instruções.

## Existe apenas um algoritmo para cada problema?

Imagine cinco cartões sobre uma mesa:

```text
12     7     25     3     18
```

Seu objetivo é encontrar o maior número.

Você provavelmente identificou a resposta apenas observando os cartões. Mas como
explicaria esse processo ao computador?

Uma possibilidade seria:

1. Considerar o primeiro número como o maior encontrado.
2. Compará-lo com o próximo número.
3. Se encontrar um número maior, atualizar o valor guardado.
4. Repetir até verificar todos os cartões.
5. Apresentar o maior número encontrado.

Podemos acompanhar esse raciocínio:

| Número observado | Maior encontrado |
| ---------------- | ---------------- |
| 12               | 12               |
| 7                | 12               |
| 25               | 25               |
| 3                | 25               |
| 18               | 25               |

Agora imagine que existissem cem cartões.

Não precisaríamos criar um algoritmo completamente diferente. Poderíamos
reutilizar as mesmas instruções.

Também poderíamos investigar outras estratégias para resolver o problema.

O importante é compreender por que nossa solução funciona.

## Experimente

### Desafio 01 — Ensinando um robô

Imagine que você precisa ensinar um robô a preparar um copo de suco de laranja.

Crie uma sequência de instruções e investigue:

- Existe alguma ação fora de ordem?
- Alguma instrução depende de outra?
- Existe algum detalhe importante que você esqueceu?
- Está claro quando a tarefa termina?

### Desafio 02 — Encontrando o menor número

Utilize os mesmos cartões:

```text
12     7     25     3     18
```

Dessa vez, seu objetivo é encontrar o menor número.

Você precisaria desenvolver um algoritmo completamente novo ou poderia
aproveitar parte da solução anterior?

Experimente representar suas instruções em português ou pseudocódigo.

## Explore com a inteligência artificial

Apresente seu algoritmo para uma inteligência artificial:

> Estou aprendendo sobre algoritmos. Simule a execução das minhas instruções,
> identifique ambiguidades, erros na ordem das ações e situações que não
> considerei. Ajude-me a melhorar meu raciocínio sem entregar uma solução
> pronta.

Se quiser continuar praticando:

> Apresente desafios do cotidiano que eu possa resolver utilizando algoritmos.
> Apresente um desafio por vez, aguarde minha resposta e aumente a dificuldade
> conforme eu evoluir. Utilize a documentação da Hurtip como referência caso
> apresente exemplos em código.

Questione as sugestões recebidas e experimente suas próprias soluções.

## Antes de continuar

Aprendemos que podemos desenvolver algoritmos antes mesmo de escrever código.

| Conceito     | Significado                                                           |
| ------------ | --------------------------------------------------------------------- |
| Algoritmo    | Sequência organizada de instruções para resolver um problema.         |
| Pseudocódigo | Representação do raciocínio sem depender de uma linguagem específica. |
| Sequência    | Ordem em que as instruções são executadas.                            |

Mas existe algo que ainda precisamos investigar.

De onde vêm as informações utilizadas por um algoritmo? O que fazemos com essas
informações? Como apresentamos o resultado?

É isso que vamos explorar no próximo capítulo.

---

[Anterior: Como pensar sobre um problema?](01-problem-solving.md) |
[Voltar ao módulo](README.md) |
[Próximo: Entrada, processamento e saída](03-input-process-output.md)
