# 04 — E quando o código não funciona?

Você escreveu um código, executou e alguma coisa não aconteceu como esperava.

E agora?

Não precisamos começar tudo novamente. Vamos descobrir o que aconteceu.

## O terminal pode ajudar

Observe:

```hurtip
create name = "Maria"

view(nam)
```

Consegue identificar o problema?

Criamos uma variável chamada `name`, mas tentamos acessar `nam`.

Para o computador, são dois nomes diferentes.

Experimente executar esse código e observe a mensagem apresentada pela Hurtip.

Ao encontrar uma mensagem de erro, procure identificar:

- Qual arquivo apresenta o problema?
- Existe alguma indicação de linha?
- O que a mensagem está tentando informar?

Essas informações podem ajudar a descobrir por onde começar.

## E quando nenhuma mensagem de erro aparece?

Lembra do jogo de perguntas que criamos?

Imagine que queremos acrescentar um ponto sempre que o jogador acertar.

```hurtip
create score = 0
create answer = read("Quanto é 5 + 5? ")

if (answer == "10") {
    view("Resposta correta!")
    score = score - 1
}

view("Pontuação:", score)
```

Ao responder corretamente, esperamos receber um ponto.

Mas o resultado será:

```text
Resposta correta!
Pontuação: -1
```

O programa executou normalmente, mas não fez aquilo que esperávamos.

Consegue descobrir por quê?

Como já vimos, nem todo erro impede a execução de um programa.

[Relembre os erros de lógica](logic/08-logical-errors.md).

## Vamos investigar nosso código?

Imagine que nosso jogo possui várias perguntas, mas a pontuação final está
incorreta.

Como podemos descobrir em qual momento o problema acontece?

Podemos utilizar `view()` para acompanhar as mudanças na pontuação.

```hurtip
create score = 0

view("Pontuação inicial:", score)

score = score + 1
view("Primeira pergunta:", score)

score = score - 1
view("Segunda pergunta:", score)

score = score + 1
view("Terceira pergunta:", score)
```

Resultado:

```text
Pontuação inicial: 0
Primeira pergunta: 1
Segunda pergunta: 0
Terceira pergunta: 1
```

Agora conseguimos observar o que aconteceu em cada etapa.

Em qual momento perdemos um ponto?

Investigar o comportamento de um programa para encontrar e corrigir problemas
faz parte de uma prática conhecida como depuração (_debugging_).

<!-- discovery:intro-debugging-01 -->

## Investigue uma parte de cada vez

Lembra das funções que criamos?

Podemos testar uma função separadamente para descobrir se ela está funcionando
como esperamos.

Imagine que criamos uma função para calcular a pontuação de um jogador:

```hurtip
function calculateScore(correctAnswers, points) {
    return correctAnswers * points
}

view(calculateScore(3, 2))
view(calculateScore(5, 2))
view(calculateScore(0, 2))
```

Resultado esperado:

```text
6
10
0
```

Se os resultados estiverem corretos, podemos continuar investigando outras
partes do programa.

Não precisamos modificar tudo de uma vez.

## Funcionou! Mas será que está tudo certo?

Imagine que nosso jogo possui três níveis de dificuldade:

- Fácil.
- Médio.
- Difícil.

Testamos o primeiro nível e tudo funcionou.

Mas e os outros?

| Situação                       | O que precisamos verificar?                     |
| ------------------------------ | ----------------------------------------------- |
| Escolher fácil                 | Apresenta perguntas fáceis?                     |
| Escolher médio                 | Apresenta perguntas médias?                     |
| Escolher difícil               | Apresenta perguntas difíceis?                   |
| Digitar uma opção inexistente  | O programa sabe o que fazer?                    |
| Pressionar Enter sem responder | O programa continua funcionando como esperamos? |

Antes de testar, pense sobre qual resultado você espera encontrar em cada
situação.

Testar diferentes possibilidades ajuda a descobrir problemas que ainda não
percebemos.

## Vamos corrigir sem perder o que já funciona?

Imagine que encontramos um problema no sistema de pontuação.

Antes de modificar o código:

1. Guarde uma cópia da versão que está funcionando.
2. Identifique a parte que apresenta o problema.
3. Modifique apenas o necessário.
4. Execute novamente.
5. Teste as outras funcionalidades.

Se modificarmos várias partes ao mesmo tempo, pode ser difícil descobrir qual
alteração resolveu ou criou um problema.

Mais adiante, vamos conhecer ferramentas que facilitam esse processo.

## Podemos investigar com a ajuda da IA?

Como já vimos, a IA pode nos ajudar a compreender o código.

Mas, em vez de pedir uma correção completa, experimente perguntar:

> Ajude-me a investigar este problema. Quero compreender sua causa antes de
> modificar o código. Apresente uma possibilidade de cada vez.

Compartilhe algumas informações:

- O código que apresenta o problema.
- A mensagem de erro, caso exista.
- O resultado que você esperava.
- O resultado que recebeu.

Quer tentar descobrir a solução por conta própria?

Experimente:

> Apresente uma pequena pista e aguarde minha tentativa antes de mostrar a
> solução.

Quando receber uma sugestão, procure entender o que precisa mudar e por quê.

## E se o problema estiver na Hurtip?

Estamos utilizando uma linguagem experimental.

Durante seus projetos, você poderá encontrar bugs, limitações ou recursos que
ainda não existem.

Mas isso não acontece apenas na Hurtip. Mesmo linguagens maduras, utilizadas há
décadas, podem apresentar bugs e limitações.

Nenhuma linguagem de programação está livre de problemas.

Mas como podemos descobrir se o problema está no nosso código ou na própria
linguagem?

Consulte a documentação e tente reproduzir o comportamento utilizando um código
menor.

Caso encontre um possível problema, reúna algumas informações:

| Informação  | O que compartilhar?                        |
| ----------- | ------------------------------------------ |
| Versão      | Qual versão da Hurtip você utiliza?        |
| Código      | Qual código permite reproduzir o problema? |
| Expectativa | O que deveria acontecer?                   |
| Resultado   | O que aconteceu?                           |
| Sistema     | Está utilizando Windows ou Linux?          |

Verifique também se alguém já compartilhou o mesmo problema.

[Explore os problemas relatados na Hurtip](https://github.com/Hurtip/Hurtip/issues).

Ainda não conseguiu identificar a causa?

Compartilhe sua descoberta com a comunidade.

Você não precisa saber corrigir um bug para ajudar a encontrá-lo.

## Um caminho para investigar problemas

```text
O que aconteceu?
       |
O que deveria acontecer?
       |
Onde pode estar o problema?
       |
O que podemos testar?
       |
A mudança resolveu o problema?
```

Podemos repetir esse processo quantas vezes forem necessárias.

## Agora é sua vez de investigar

Volte ao jogo de perguntas que criamos.

Experimente modificar alguma instrução e observe o que acontece.

- [ ] Altere uma condição.
- [ ] Modifique o cálculo da pontuação.
- [ ] Utilize o nome incorreto de uma variável.
- [ ] Experimente respostas inesperadas.
- [ ] Identifique e corrija os problemas encontrados.

Antes de pedir ajuda, tente descobrir o que está acontecendo.

Se precisar, utilize a IA para receber pistas.

## Encontrou algo interessante?

Uma solução, um possível bug ou uma limitação?

Compartilhe com a comunidade.

Outra pessoa pode estar enfrentando a mesma dificuldade.

Na próxima etapa, vamos descobrir como aproveitar o código que já criamos em
outros projetos.

---

[Anterior: Aprendendo e criando com IA](03-learning-with-ai.md) |
[Próximo: Criando código reutilizável](05-first-library.md)
