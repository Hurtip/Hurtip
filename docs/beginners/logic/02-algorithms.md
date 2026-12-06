# O que é um algoritmo?

Você já seguiu uma receita para preparar alguma coisa?

Mesmo sem perceber, provavelmente já utilizou algo muito próximo de um
algoritmo.

Imagine que você deseja preparar um bolo, mas nunca fez isso antes.

Você procura uma receita, separa os ingredientes e começa a seguir as
instruções.

Vamos imaginar uma receita simplificada:

1. Separar os ingredientes.
2. Misturar os ingredientes.
3. Colocar a massa em uma forma.
4. Preaquecer o forno.
5. Colocar a forma no forno.
6. Aguardar o tempo necessário.
7. Verificar se o bolo está pronto.
8. Retirar o bolo do forno quando estiver pronto.

Agora imagine que algumas dessas instruções fossem executadas em uma ordem
diferente.

O que aconteceria se colocássemos a forma no forno antes de preparar a massa?

E se esquecêssemos algum ingrediente?

Na programação, a ordem das instruções também pode influenciar diretamente o
resultado.

## Afinal, o que é um algoritmo?

Um algoritmo é uma sequência organizada e finita de instruções para resolver um
problema ou realizar determinada tarefa.

Não precisamos de um computador ou de uma linguagem de programação para
desenvolver um algoritmo.

Podemos utilizar palavras, desenhos, diagramas ou qualquer outra forma que nos
permita representar nossas instruções com clareza.

Uma receita não é necessariamente um programa de computador, mas existe uma
relação interessante entre os dois: ambos podem descrever instruções para
alcançar determinado resultado.

## O computador sabe o que estamos pensando?

Imagine que você precisa ensinar um robô a preparar um sanduíche.

Você simplesmente diz:

> Prepare um sanduíche para mim.

Parece uma instrução simples, mas o robô sabe como preparar um sanduíche?

Se ele ainda não possui instruções para realizar essa tarefa, precisaremos
explicar o que deve fazer.

Podemos começar assim:

1. Pegar duas fatias de pão.
2. Colocar uma fatia sobre um prato.
3. Colocar uma fatia de queijo sobre o pão.
4. Colocar a segunda fatia de pão sobre o queijo.

Agora temos instruções mais específicas.

Mas e se o pão tiver acabado?

Lembra da situação do mercado que exploramos no capítulo anterior?

Novamente, encontramos uma situação que não estava prevista em nossas
instruções.

Desenvolver um algoritmo também envolve pensar sobre essas possibilidades.

## Representando nossas instruções

Podemos organizar nossas ideias de uma maneira que se aproxima da programação,
mesmo sem utilizar uma linguagem específica.

Veja este exemplo:

```text
INÍCIO

    Procurar o pão

    SE houver pão
        Preparar o sanduíche
    SENÃO
        Informar que o pão acabou

FIM
```

Essa forma de representar instruções é conhecida como pseudocódigo.

Não existe uma sintaxe universal para escrever pseudocódigo. Seu objetivo é
facilitar a representação e a compreensão do nosso raciocínio.

Por enquanto, não se preocupe em memorizar palavras como `SE` ou `SENÃO`.

Vamos explorar essas decisões nos próximos capítulos.

## Existe apenas um algoritmo para cada problema?

Imagine que existem cinco cartões sobre uma mesa:

```text
12     7     25     3     18
```

Seu objetivo é encontrar o maior número.

Você provavelmente conseguiu identificar a resposta apenas observando os
cartões.

Mas como explicaria ao computador o que fez?

Uma possibilidade seria:

1. Considerar o primeiro número como o maior encontrado.
2. Compará-lo com o próximo número.
3. Se o próximo número for maior, guardar esse novo valor.
4. Continuar comparando até verificar todos os cartões.
5. Apresentar o maior número encontrado.

Agora imagine que existissem cem cartões.

Precisaríamos criar um algoritmo completamente diferente?

Não. Podemos aplicar as mesmas instruções a uma quantidade maior de cartões.

Também podemos investigar outras maneiras de resolver esse problema.

O importante é compreender por que nossas instruções funcionam e em quais
situações podem ser utilizadas.

## Experimente

### Desafio 01 — Ensinando um robô

Imagine que você precisa ensinar um robô a preparar um copo de suco de laranja.

Ele consegue executar ações simples, mas ainda não sabe preparar o suco.

Crie uma sequência de instruções para ajudá-lo.

Depois, leia suas próprias instruções e tente identificar:

- Existe alguma ação fora de ordem?
- Alguma instrução depende de outra?
- Existe algum detalhe importante que você esqueceu?
- Está claro quando a tarefa termina?

### Desafio 02 — Encontrando o menor número

Utilize os mesmos cartões que apresentamos anteriormente:

```text
12     7     25     3     18
```

Dessa vez, seu objetivo é encontrar o menor número.

Desenvolva suas próprias instruções.

Você precisaria criar uma solução completamente nova ou poderia aproveitar parte
do algoritmo anterior?

Experimente antes de continuar.

## Explore com a inteligência artificial

Você pode utilizar a inteligência artificial para investigar os algoritmos que
desenvolveu.

Experimente perguntar:

> Estou aprendendo sobre algoritmos. Vou apresentar uma sequência de instruções
> que desenvolvi. Simule sua execução, seguindo apenas as instruções que
> escrevi. Identifique possíveis ambiguidades, erros na ordem das ações e
> situações que não considerei. Ajude-me a melhorar meu algoritmo sem entregar
> uma solução pronta.

Se quiser continuar praticando:

> Apresente desafios do cotidiano que eu possa resolver criando algoritmos em
> linguagem natural ou pseudocódigo. Apresente um desafio por vez, aguarde minha
> resposta e avalie meu raciocínio. Aumente a dificuldade conforme eu evoluir.

Questione as sugestões recebidas e experimente suas próprias soluções.

## Antes de continuar

Um algoritmo pode começar com uma ideia escrita em um pedaço de papel.

Não precisamos conhecer uma linguagem de programação para organizar nossas
instruções, testar possibilidades e encontrar soluções.

Mas existe algo que ainda precisamos investigar.

De onde vêm as informações utilizadas por um algoritmo? O que fazemos com essas
informações? Como apresentamos o resultado?

É isso que vamos explorar no próximo capítulo.

---

[Anterior: Como pensar sobre um problema?](01-problem-solving.md) |
[Voltar ao módulo](README.md) |
[Próximo: Entrada, processamento e saída](03-input-process-output.md)
