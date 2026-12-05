# Tomando decisões

Você já parou para pensar em quantas decisões toma durante um único dia?

Se estiver chovendo, talvez leve um guarda-chuva. Se estiver com fome, procure
algo para comer. Se a bateria do celular estiver acabando, procure um
carregador.

Em cada uma dessas situações, observamos uma condição antes de decidir o que
fazer.

Na programação, podemos utilizar um raciocínio semelhante.

## Voltando ao mercado

Lembra daquele dia em que sua mãe pediu para você comprar um suco de laranja?

Vamos recuperar parte das instruções:

> Se encontrar o suco da marca solicitada, compre. Caso contrário, procure um
> suco de outra marca.

Agora temos dois caminhos possíveis.

A decisão depende de uma informação: a disponibilidade do produto.

Podemos representar esse raciocínio da seguinte maneira:

```text
O suco está disponível?
          |
   +------+------+
   |             |
  SIM           NÃO
   |             |
Comprar     Procurar outra
 o suco          marca
```

Não precisamos executar todas as instruções. Executamos aquelas que correspondem
à situação encontrada.

Na programação, chamamos isso de estrutura condicional.

## Verdadeiro ou falso?

Imagine que precisamos responder à seguinte pergunta:

> O suco custa menos de R$ 10,00?

Se o suco custa R$ 8,00, a resposta é verdadeira.

Se custa R$ 12,00, a resposta é falsa.

Podemos representar essa condição em pseudocódigo:

```text
SE preço < 10
    Informar que o suco custa menos de 10 reais
SENÃO
    Informar que o suco custa 10 reais ou mais
```

A expressão `preço < 10` representa uma comparação.

O resultado dessa comparação determina qual caminho será seguido.

Existem diferentes maneiras de comparar informações:

| Símbolo | Significado      |
| ------- | ---------------- |
| `==`    | Igual a          |
| `!=`    | Diferente de     |
| `>`     | Maior que        |
| `<`     | Menor que        |
| `>=`    | Maior ou igual a |
| `<=`    | Menor ou igual a |

Esses símbolos são utilizados na Hurtip e em diversas outras linguagens de
programação, embora possam variar dependendo da linguagem.

Não se preocupe em memorizá-los agora. Procure compreender o que cada comparação
representa.

## Podemos ter mais de dois caminhos?

Imagine que você deseja desenvolver um sistema para controlar a temperatura de
um ambiente.

Podemos estabelecer algumas regras:

- Abaixo de 20 graus, ligar o aquecedor.
- Acima de 28 graus, ligar o ventilador.
- Entre essas temperaturas, manter os dois desligados.

Podemos organizar nossas instruções:

```text
SE temperatura < 20
    Desligar ventilador
    Ligar aquecedor

SENÃO SE temperatura > 28
    Desligar aquecedor
    Ligar ventilador

SENÃO
    Desligar aquecedor
    Desligar ventilador
```

Agora temos três caminhos possíveis.

Perceba que também definimos o que deve acontecer com os equipamentos que não
precisam funcionar.

Imagine que o aquecedor estava ligado e a temperatura aumentou.

Se apenas ligássemos o ventilador, sem desligar o aquecedor, poderíamos manter
os dois equipamentos funcionando ao mesmo tempo.

Uma pequena instrução que esquecemos pode produzir um comportamento diferente
daquele que desejamos.

## Cuidado com os limites

Vamos imaginar que o suco custa exatamente R$ 10,00.

Se nossa instrução fosse:

```text
SE preço < 10
    Comprar o suco
SENÃO
    Não comprar
```

O suco seria comprado?

Não.

Dez não é menor que dez.

Mas imagine que nossa intenção fosse permitir a compra de produtos que custam
até R$ 10,00.

Nesse caso, precisaríamos utilizar outra comparação:

```text
SE preço <= 10
    Comprar o suco
SENÃO
    Não comprar
```

Mudamos apenas um símbolo, mas alteramos o comportamento da nossa solução.

Esses pequenos detalhes fazem diferença.

Quando desenvolver suas próprias condições, experimente testar valores próximos
dos limites que você estabeleceu.

## Experimente

### Desafio 01 — Um elevador

Imagine que você está desenvolvendo as instruções para controlar um elevador.

Uma pessoa está no terceiro andar e solicita o elevador.

O que deveria acontecer se o elevador estivesse:

- No primeiro andar?
- No quinto andar?
- No próprio terceiro andar?

Organize suas condições e determine qual ação deveria ser executada em cada
situação.

### Desafio 02 — Quanto posso gastar?

Imagine que você possui R$ 50,00 para realizar uma compra.

Desenvolva instruções que apresentem uma mensagem diferente para cada situação:

- O valor da compra é menor que o dinheiro disponível.
- O valor da compra é exatamente igual ao dinheiro disponível.
- O valor da compra ultrapassa o dinheiro disponível.

Experimente utilizar pseudocódigo e teste suas instruções com diferentes
valores.

## Explore com a inteligência artificial

Apresente suas condições para uma inteligência artificial e experimente
perguntar:

> Estou aprendendo sobre estruturas condicionais. Analise minhas instruções,
> identifique situações que não considerei e apresente valores que possam
> revelar falhas nas minhas comparações. Não corrija imediatamente minha
> solução. Permita que eu investigue e tente corrigir os problemas.

Se quiser continuar praticando:

> Apresente situações do cotidiano em que eu precise tomar decisões utilizando
> condições e comparações. Apresente um desafio por vez, aguarde minha resposta
> e indique o que posso melhorar. Aumente a dificuldade conforme eu evoluir.

Experimente também criar condições relacionadas a situações que você encontra no
seu próprio dia a dia.

## Antes de continuar

Aprendemos que nossas instruções podem seguir diferentes caminhos dependendo das
informações recebidas.

Mas será que uma única condição é sempre suficiente?

Imagine que você encontrou o suco no mercado, mas ele está vencido.

Não basta verificar se o produto está disponível. Também precisamos verificar se
ele está dentro da validade.

Como podemos combinar essas duas condições?

É isso que vamos explorar no próximo capítulo.

---

[Anterior: Entrada, processamento e saída](03-input-process-output.md) |
[Voltar ao módulo](README.md) |
[Próximo: Combinando condições lógicas](05-logical-operators.md)
