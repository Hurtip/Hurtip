# Entrada, processamento e saída

Imagine que você está no mercado e deseja saber quanto vai gastar antes de
chegar ao caixa.

Você encontrou três produtos:

| Produto         | Preço    |
| --------------- | -------- |
| Suco de laranja | R$ 8,00  |
| Pão             | R$ 6,00  |
| Queijo          | R$ 12,00 |

Como descobrir o valor total da compra?

Você precisa conhecer os preços, realizar uma soma e obter o resultado.

Acabamos de realizar três etapas que estão presentes em muitos programas:
entrada, processamento e saída.

## De onde vêm as informações?

Para calcular o valor da compra, precisamos conhecer o preço dos produtos.

Essas informações são nossas entradas.

Mas imagine que você decidiu comprar dois sucos de laranja.

Agora precisamos conhecer não apenas o preço, mas também a quantidade de cada
produto.

Uma informação que inicialmente parecia desnecessária passou a ser importante
para resolver nosso problema.

Na programação, precisamos identificar quais informações são necessárias para
que nossas instruções possam ser executadas corretamente.

## O que fazemos com essas informações?

Agora que conhecemos os preços e as quantidades, podemos realizar nossos
cálculos.

```text
Suco:   8 × 2 = 16
Pão:    6 × 1 =  6
Queijo: 12 × 1 = 12

Total: 34
```

Utilizamos as informações recebidas, aplicamos algumas instruções e chegamos a
um resultado.

Essa etapa é chamada de processamento.

Depois, podemos apresentar o valor total da compra.

Essa é nossa saída.

Podemos representar esse processo da seguinte maneira:

```text
ENTRADA
Preços e quantidades
        |
        v
PROCESSAMENTO
Calcular o valor total
        |
        v
SAÍDA
R$ 34,00
```

Perceba que ainda não precisamos escrever nenhuma linha de código para
compreender o funcionamento desse programa.

## Toda entrada vem de um teclado?

Imagine uma lâmpada que acende automaticamente quando o ambiente fica escuro.

Ninguém precisa digitar uma informação para que ela funcione.

Podemos utilizar um sensor para identificar a quantidade de luz presente no
ambiente.

O sistema recebe essa informação, verifica se o ambiente está escuro e decide se
deve acender a lâmpada.

```text
ENTRADA
Informação do sensor de luz
        |
        v
PROCESSAMENTO
Verificar a luminosidade
        |
        v
SAÍDA
Acender ou apagar a lâmpada
```

Nesse exemplo, nossa entrada veio de um componente eletrônico e nossa saída foi
uma ação no mundo físico.

As entradas podem vir de diferentes lugares:

- Um teclado.
- Um sensor.
- Uma câmera.
- Um arquivo.
- Outro programa.

As saídas também podem assumir diferentes formas:

- Uma mensagem na tela.
- Um arquivo criado.
- Um som.
- Uma informação enviada para outro programa.
- Um componente eletrônico acionado.

A programação não está limitada ao que acontece dentro de uma tela.

## E se recebermos uma informação incorreta?

Vamos voltar ao nosso exemplo do mercado.

Imagine que alguém informou uma quantidade negativa de sucos.

```text
Preço: R$ 8,00
Quantidade: -2
Total: R$ -16,00
```

Matematicamente, o cálculo está correto.

Mas esse resultado faz sentido para uma compra comum?

O programa executou suas instruções, porém recebeu uma informação que não
deveria aceitar nessa situação.

Poderíamos verificar a quantidade antes de realizar o cálculo.

Esse processo é conhecido como validação.

Não basta saber o que fazer com uma informação. Também precisamos compreender
quais informações fazem sentido dentro do problema que estamos resolvendo.

## Experimente

### Desafio 01 — Quanto ainda posso gastar?

Imagine que você foi ao mercado com R$ 50,00 e deseja saber quanto dinheiro
ainda possui depois de escolher seus produtos.

Pense sobre:

- Quais informações você precisa receber?
- Quais cálculos precisa realizar?
- Qual resultado precisa apresentar?
- O que acontece se o valor da compra ultrapassar o dinheiro disponível?

Organize sua solução identificando a entrada, o processamento e a saída.

### Desafio 02 — Um ventilador inteligente

Imagine que você deseja criar um ventilador que funciona automaticamente de
acordo com a temperatura do ambiente.

- De onde viria a informação sobre a temperatura?
- Como o sistema decidiria quando ligar o ventilador?
- O que aconteceria quando a temperatura diminuísse?
- E se o sensor deixasse de funcionar?

Desenvolva suas próprias instruções.

Não precisamos conhecer eletrônica para começar a pensar sobre o funcionamento
desse sistema.

## Explore com a inteligência artificial

Experimente apresentar suas soluções para uma inteligência artificial:

> Estou aprendendo sobre entrada, processamento e saída. Analise minha solução,
> identifique quais informações são necessárias, quais instruções precisam ser
> executadas e quais resultados devem ser produzidos. Questione possíveis
> informações inválidas e me ajude a melhorar meu raciocínio sem entregar uma
> solução pronta.

Se quiser continuar praticando:

> Apresente situações do cotidiano em que eu precise identificar a entrada, o
> processamento e a saída. Apresente uma situação por vez, aguarde minha
> resposta e indique os pontos que posso melhorar. Aumente a dificuldade
> conforme eu evoluir.

Experimente também pedir situações relacionadas a jogos, eletrônica, segurança
ou qualquer outra área que desperte sua curiosidade.

## Antes de continuar

Um programa pode receber informações, executar instruções e produzir resultados.

Mas nem sempre queremos executar as mesmas instruções para todas as informações
recebidas.

Lembra daquele dia em que sua mãe pediu para você ir ao mercado?

Dependendo dos produtos disponíveis, você precisaria tomar decisões diferentes.

No próximo capítulo, vamos explorar como podemos representar essas decisões
dentro de um algoritmo.

---

[Anterior: O que é um algoritmo?](02-algorithms.md) |
[Voltar ao módulo](README.md) | [Próximo: Tomando decisões](04-decisions.md)
