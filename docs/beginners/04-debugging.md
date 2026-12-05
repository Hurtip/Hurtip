# 04 — E quando o código não funciona?

Você escreveu um código, executou e alguma coisa não aconteceu como esperava.

E agora?

Encontrar problemas faz parte da programação, independentemente do seu nível de
experiência.

Mas existe algo interessante nisso: cada problema pode revelar alguma coisa que
ainda não conhecemos.

Vamos aprender a investigar.

## O que aconteceu?

Antes de tentar corrigir um código, precisamos entender o que está acontecendo.

Imagine que você escreveu:

```hurtip
create name = "Maria"

view(nam)
```

Existe alguma coisa diferente nesse código?

Criamos uma variável chamada `name`, mas tentamos acessar uma variável chamada
`nam`.

O computador não sabe que estamos falando da mesma informação.

Para nós, pode parecer apenas um pequeno erro de digitação. Para o programa, são
dois nomes diferentes.

Experimente executar esse código e observe a mensagem apresentada pela Hurtip.

Depois, corrija o nome da variável e execute novamente.

## O terminal pode estar tentando ajudar você

Quando alguma coisa não funciona, a Hurtip pode apresentar uma mensagem de erro
no terminal.

Em vez de ignorar essa mensagem, tente investigar o que ela está dizendo.

Procure identificar:

- Qual arquivo estava sendo executado?
- Existe alguma indicação de linha?
- Qual informação aparece na mensagem?
- O problema aconteceu antes ou durante a execução?

Nem sempre vamos compreender uma mensagem de erro de primeira.

Você pode consultar a documentação, pesquisar ou pedir ajuda para entender o que
aconteceu.

O importante é não ignorar as informações que temos disponíveis.

## Nem todo problema apresenta uma mensagem de erro

Imagine que estamos criando uma ferramenta para calcular o preço total de uma
compra.

```hurtip
create price = 20
create quantity = 3

create total = price + quantity

view("Total:", total)
```

O programa pode executar normalmente.

Mas o resultado será:

```text
Total: 23
```

Era isso que esperávamos?

Se cada produto custa 20 reais e estamos comprando três unidades, o resultado
deveria ser 60.

O problema não está na sintaxe, mas na lógica utilizada.

Precisamos multiplicar os valores:

```hurtip
create total = price * quantity
```

Um programa funcionar não significa necessariamente que ele está fazendo o que
deveria.

Por isso, precisamos observar os resultados.

## Que tipo de problema encontramos?

Durante o desenvolvimento, podemos encontrar diferentes situações.

| Tipo de problema | O que acontece?                                                 |
| ---------------- | --------------------------------------------------------------- |
| Sintaxe          | Escrevemos algo que a linguagem não consegue interpretar.       |
| Execução         | Um problema aparece enquanto o programa está funcionando.       |
| Lógica           | O programa funciona, mas apresenta um comportamento inesperado. |

Não precisa decorar essas categorias.

Elas podem ajudar você a entender por onde começar uma investigação.

## Vamos observar o que acontece dentro do programa?

Imagine que estamos trabalhando com uma pontuação.

```hurtip
create score = 0

score = score + 10
score = score + 5
score = score - 3

view("Pontuação:", score)
```

Antes de executar, tente descobrir qual será o resultado.

Mas e se quisermos acompanhar cada mudança?

Podemos utilizar `view()` para observar os valores durante a execução.

```hurtip
create score = 0

view("Pontuação inicial:", score)

score = score + 10
view("Depois de adicionar 10:", score)

score = score + 5
view("Depois de adicionar 5:", score)

score = score - 3
view("Depois de remover 3:", score)
```

Resultado esperado:

```text
Pontuação inicial: 0
Depois de adicionar 10: 10
Depois de adicionar 5: 15
Depois de remover 3: 12
```

Agora conseguimos acompanhar o que aconteceu em cada etapa.

Essa é uma maneira simples de investigar o comportamento de um programa.

Podemos utilizar a mesma ideia em projetos maiores.

## E se investigarmos apenas uma parte?

Imagine que você está desenvolvendo um programa com várias funções e encontrou
um resultado inesperado.

Precisamos investigar tudo de uma vez?

Não necessariamente.

Podemos separar uma pequena parte do código e descobrir se ela funciona como
esperamos.

```hurtip
function calculateTotal(price, quantity)
{
    return price * quantity
}

view(calculateTotal(10, 3))
view(calculateTotal(5, 2))
view(calculateTotal(0, 10))
```

Resultado esperado:

```text
30
10
0
```

Agora estamos observando apenas a função responsável pelo cálculo.

Se essa parte funciona como esperamos, podemos investigar outras
responsabilidades do programa.

Essa maneira de pensar pode facilitar a investigação de problemas mais
complexos.

## Uma mudança de cada vez

Imagine que seu programa não está funcionando e você decide modificar cinco
partes do código ao mesmo tempo.

Depois disso, o problema desaparece.

Mas qual mudança resolveu o problema?

E se aparecer outro erro?

Sempre que possível, experimente realizar uma mudança de cada vez.

Observe o resultado antes de continuar.

Assim, conseguimos compreender melhor a relação entre nossas decisões e o
comportamento do programa.

## Vamos investigar um problema?

Observe o código:

```hurtip
create counter = 1

while (counter <= 5) {
    view(counter)
    counter = counter + 2
}
```

Imagine que nossa intenção seja exibir todos os números de 1 até 5.

Antes de executar, pense:

- Qual é o valor inicial de `counter`?
- Quanto adicionamos a cada repetição?
- Quando a repetição termina?
- Quais números serão exibidos?

Execute o código e compare o resultado com sua expectativa.

Agora tente modificar apenas o que for necessário para atingir o comportamento
desejado.

Não precisa pedir uma solução imediatamente.

Experimente investigar.

## Onde a IA pode ajudar?

Encontrou um problema que ainda não consegue compreender?

Podemos utilizar a IA para investigar.

Mas, em vez de simplesmente pedir:

> Corrija meu código.

Experimente:

> Estou aprendendo programação com a Hurtip. Ajude-me a entender o que está
> causando esse problema antes de apresentar uma solução. Quero investigar uma
> possibilidade de cada vez.

Compartilhe o código, a mensagem de erro e o comportamento que você esperava.

Você também pode perguntar:

> Quais partes desse código podemos observar para descobrir onde o problema
> acontece?

Ou:

> Apresente uma pequena pista e aguarde minha tentativa antes de mostrar a
> solução completa.

Você pode pedir uma solução completa quando precisar.

Mas compreender a causa do problema pode ajudar você a lidar com situações
semelhantes no futuro.

## A IA sugeriu uma correção. E agora?

Antes de substituir seu código, tente descobrir:

- O que foi modificado?
- Por que essa mudança pode resolver o problema?
- Existe alguma consequência para outras partes do programa?
- A solução utiliza recursos disponíveis na Hurtip?
- Como podemos verificar se o problema realmente foi resolvido?

Consulte a documentação e execute os testes necessários.

Não precisamos aceitar uma solução apenas porque ela parece convincente.

## Vamos testar situações diferentes?

Imagine que criamos uma função responsável por calcular o dobro de um número.

```hurtip
function doubleValue(value)
{
    return value * 2
}

view(doubleValue(5))
```

O resultado esperado é 10.

Mas podemos explorar outras situações:

```hurtip
view(doubleValue(0))
view(doubleValue(-5))
view(doubleValue(2.5))
```

Antes de executar, tente descobrir os resultados.

Agora pense em outros valores que poderiam ser interessantes para testar.

Estamos começando a desenvolver o hábito de validar nossas soluções.

Esse hábito será importante quando começarmos a desenvolver bibliotecas e
colaborar com outros projetos.

## E se o problema estiver na própria Hurtip?

A Hurtip é experimental.

Durante seus projetos, você poderá encontrar comportamentos inesperados,
limitações ou funcionalidades que ainda precisam ser desenvolvidas.

Nem todo problema estará necessariamente no seu código.

Se encontrar algo estranho, tente reunir algumas informações:

- O que você estava tentando fazer?
- Qual código permite reproduzir o problema?
- Qual resultado você esperava?
- Qual resultado recebeu?
- Qual versão da Hurtip estava utilizando?

Sempre que possível, tente reproduzir o problema com um exemplo pequeno.

Você pode compartilhar essas informações com a comunidade ou abrir uma Issue no
repositório.

[Compartilhar um problema com a Hurtip](https://github.com/Hurtip/Hurtip/issues)

Não precisa saber como corrigir o problema para ajudar a identificá-lo.

Seu apontamento pode ajudar outras pessoas a investigar uma situação que ainda
não conhecíamos.

## Encontrou uma solução? Compartilhe

Talvez você tenha passado algum tempo investigando um problema e finalmente
descobriu sua causa.

Que tal compartilhar o que aprendeu?

Você pode explicar:

- O problema que encontrou.
- Como começou a investigação.
- Quais possibilidades considerou.
- O que resolveu o problema.

Outra pessoa pode estar enfrentando exatamente a mesma situação.

O conhecimento que você adquiriu durante essa experiência também pode fazer
parte da comunidade.

## Um caminho para investigar problemas

Não existe uma sequência obrigatória, mas podemos utilizar algumas etapas como
referência:

```text
Observar o problema
        |
Entender o comportamento esperado
        |
Investigar possíveis causas
        |
Experimentar uma mudança
        |
Executar e comparar os resultados
        |
Compartilhar o que descobrimos
```

Durante a investigação, podemos voltar a qualquer etapa.

O importante é compreender o que estamos fazendo e por quê.

## O que podemos explorar agora?

Volte ao jogo de perguntas que desenvolvemos anteriormente.

Experimente responder de maneiras diferentes, modificar a pontuação ou alterar
alguma condição.

Observe como o programa reage.

Se encontrar um comportamento inesperado, tente investigar antes de pedir uma
solução.

Você pode utilizar a IA, consultar a documentação ou conversar com outras
pessoas durante esse processo.

## Quer explorar mais?

- [Referência da linguagem](../language-reference.md)
- [Diagnósticos](../diagnostics.md)
- [Testes](../testing.md)
- [Issues da Hurtip](https://github.com/Hurtip/Hurtip/issues)

Na próxima etapa, vamos descobrir como organizar código que poderá ser utilizado
em diferentes programas.

Talvez alguma coisa que você desenvolva também seja útil para outras pessoas.

---

**Etapa anterior:** [Aprendendo e criando com IA](03-learning-with-ai.md)

**Próxima etapa:** [Criando código em algo reutilizável](05-first-library.md)

[Voltar ao guia para iniciantes](README.md)
