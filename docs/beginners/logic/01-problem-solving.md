# Como pensar sobre um problema?

Imagine que você chegou em casa, tentou acender a luz e percebeu que ela não
funcionou.

O que você faria?

Talvez apertasse o interruptor novamente, verificasse se existe energia nas
outras partes da casa ou suspeitasse que a lâmpada está queimada.

Antes mesmo de encontrar uma solução, você já começou a:

- Observar o problema.
- Levantar possibilidades.
- Testar suas ideias.
- Investigar os resultados.

Esse processo também faz parte da programação.

## Lembra daquele dia em que sua mãe pediu para você ir ao mercado?

Imagine que sua mãe pediu para você comprar um suco de laranja de determinada
marca.

Você chega ao mercado, procura pelo suco e percebe que não tem.

E agora?

Ela explicou o que você deveria comprar, mas não explicou o que fazer caso não
encontrasse o produto.

Você encontra um refrigerante de laranja e decide levá-lo para casa.

Afinal, também possui sabor de laranja, certo?

Mas não é a mesma coisa.

Provavelmente sua mãe não ficará muito feliz com essa decisão. Ela pediu um
suco, não um refrigerante.

Você tomou uma decisão que não estava prevista nas instruções recebidas.

## E se você fosse um computador?

Imagine que estamos desenvolvendo um programa responsável por realizar essa
compra.

Nossas instruções seriam:

1. Ir até o mercado.
2. Encontrar o suco solicitado.
3. Comprar o suco.
4. Voltar para casa.

Na Hurtip, podemos representar essa sequência:

```hurtip
view("Ir até o mercado")
view("Encontrar o suco solicitado")
view("Comprar o suco")
view("Voltar para casa")
```

A função `view()` apresenta informações no terminal.

Nesse exemplo, nosso programa apenas exibe as instruções. Ele ainda não consegue
realizar uma compra ou verificar se o produto existe.

Mas o que acontece quando não encontramos o suco?

Nosso programa continuará apresentando a instrução de comprar, mesmo que o
produto esteja indisponível.

O problema não está necessariamente na linguagem de programação, mas nas
instruções que desenvolvemos.

## Investigando outras possibilidades

Imagine que sua mãe tivesse explicado um pouco mais:

> Compre um suco de laranja dessa marca. Se não encontrar, procure um de outra
> marca. Se não tiver nenhum suco de laranja, veja se tem a própria fruta. Se
> não encontrar nenhuma dessas opções, repita a busca no outro mercado. Caso
> também não encontre, volte para casa sem comprar.

Podemos organizar parte desse raciocínio:

```text
Procurar o suco solicitado
           |
     Encontrou?
      /       \
    SIM       NÃO
     |         |
  Comprar    Procurar
   o suco   outra marca
```

O objetivo continua sendo o mesmo, mas agora temos instruções para lidar com
diferentes possibilidades.

Também sabemos quando devemos parar de procurar.

Antes de melhorar nosso código, melhoramos nosso raciocínio.

## Precisamos explicar absolutamente tudo?

Imagine que sua mãe entregasse uma folha inteira de instruções para você comprar
um simples suco.

Ela explicou como entrar no mercado, qual pé utilizar primeiro, como percorrer
os corredores e como segurar os produtos.

Quanto tempo você levaria apenas para ler essas instruções?

Agora imagine que, a cada mercado visitado, você precisasse consultar novamente
toda aquela folha.

E se precisasse visitar cem mercados?

Você provavelmente gastaria mais tempo e esforço do que o necessário.

Na programação, podemos encontrar situações semelhantes.

A falta de detalhes importantes pode comprometer uma solução. Mas instruções e
verificações desnecessárias também podem aumentar o trabalho realizado pelo
programa.

Isso não significa que um código menor será sempre mais eficiente.

O objetivo é compreender quais instruções são necessárias, quais podem ser
reutilizadas e quais podem ser evitadas.

Mais adiante, vamos explorar como essas decisões influenciam a eficiência de um
programa.

## Como podemos começar a pensar?

Antes de desenvolver uma solução, experimente fazer algumas perguntas:

| Pergunta                 | O que precisamos compreender?       |
| ------------------------ | ----------------------------------- |
| Qual é o problema?       | O que precisamos resolver.          |
| Qual é o objetivo?       | O resultado que desejamos alcançar. |
| Quais informações temos? | O que sabemos antes de começar.     |
| O que pode acontecer?    | As diferentes possibilidades.       |
| Quando devemos parar?    | Quando a tarefa estará concluída.   |

Não precisamos encontrar todas as respostas imediatamente.

Podemos descobrir novas informações enquanto investigamos o problema.

## Experimente

Você não precisa de um computador para realizar os próximos desafios.

### Desafio 01 — Organizando uma mochila

Imagine que você precisa preparar uma mochila para um dia fora de casa.

- Quais informações precisa conhecer antes de escolher os objetos?
- O que levaria se estivesse chovendo?
- O que faria se não houvesse espaço suficiente?

Organize suas instruções e identifique quais detalhes são realmente necessários.

### Desafio 02 — Voltando ao mercado

Vamos continuar explorando a história do suco.

- E se o suco estiver vencido?
- E se o preço estiver acima do valor disponível?
- E se o segundo mercado estiver fechado?

Experimente melhorar as instruções sem torná-las desnecessariamente complexas.

## Explore com a inteligência artificial

Apresente suas instruções para uma inteligência artificial:

> Estou aprendendo lógica de programação. Analise minhas instruções, identifique
> detalhes importantes que estão faltando e questione aqueles que parecem
> desnecessários. Não entregue uma solução pronta. Ajude-me a melhorar meu
> próprio raciocínio.

Se quiser continuar praticando:

> Apresente situações do cotidiano em que eu precise criar uma sequência de
> instruções para resolver um problema. Apresente uma situação por vez, aguarde
> minha resposta, destaque o que fiz bem e indique os pontos que posso melhorar.
> Aumente a dificuldade conforme eu evoluir, sem entregar soluções prontas.

Investigue as sugestões recebidas, questione as respostas e decida quais
realmente fazem sentido.

Você não precisa esperar pelo próximo capítulo para continuar aprendendo.
Explore outras situações e descubra diferentes maneiras de resolver problemas.

## Antes de continuar

Programar não começa necessariamente escrevendo código.

Antes de construir uma solução, precisamos compreender o problema, identificar
as informações importantes e investigar possibilidades.

Não precisamos encontrar uma solução perfeita logo na primeira tentativa.

Podemos começar com uma ideia, questioná-la e melhorá-la enquanto aprendemos.

No próximo capítulo, vamos descobrir como organizar nossas instruções e
compreender o que chamamos de algoritmo.

---

[Voltar ao módulo](README.md) |
[Próximo: O que é um algoritmo?](02-algorithms.md)
