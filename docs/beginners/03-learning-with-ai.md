# 03 — Aprendendo e criando com IA

Existe uma diferença entre pedir para a inteligência artificial criar um
programa e aprender programação enquanto construímos esse programa com ela.

Podemos utilizar a IA para compreender conceitos, explorar ideias, investigar
problemas e desenvolver nossos próprios projetos.

Vamos experimentar?

## Você não precisa saber tudo para começar

Talvez você tenha uma ideia, mas ainda não saiba como desenvolvê-la.

Experimente perguntar:

> Estou começando a aprender programação. Tenho interesse em música, eletrônica
> e tecnologia. Que pequenos projetos posso desenvolver enquanto aprendo lógica
> de programação?

Substitua esses interesses pelos seus.

O conhecimento que você possui em outras áreas pode ser um ótimo ponto de
partida.

## Quem está tomando as decisões?

Imagine que queremos criar uma calculadora.

Poderíamos pedir:

> Crie uma calculadora completa para mim.

Ou experimentar outra abordagem:

> Quero desenvolver uma calculadora enquanto aprendo programação. Ajude-me a
> entender o problema, explorar possibilidades e participar das decisões.

Nas duas situações, podemos utilizar a IA para escrever código. Na segunda,
também participamos do raciocínio e da construção do programa.

## Utilize a IA para aprender

Observe:

```hurtip
create counter = 1

while (counter <= 5) {
    view(counter)
    counter = counter + 1
}
```

Ainda não compreendeu como a repetição funciona?

Experimente perguntar:

> Explique esse código utilizando uma situação do cotidiano. Depois, apresente
> um pequeno desafio para verificar se compreendi seu funcionamento.

Você também pode pedir explicações diferentes, exemplos práticos e exercícios
progressivos.

Não precisamos utilizar a IA apenas para receber respostas. Podemos utilizá-la
para desenvolver nosso raciocínio.

[Explore padrões e repetições](logic/06-repetition.md).

## Antes do código, entenda o problema

Imagine que queremos desenvolver um programa para organizar nossos gastos.

Podemos dividir o problema em pequenas responsabilidades:

1. Receber informações sobre os gastos.
2. Armazenar os valores.
3. Calcular o total.
4. Apresentar o resultado.

Vamos começar pelo cálculo:

```hurtip
function calculateTotal(first, second) {
    return first + second
}

create total = calculateTotal(25, 15)

view("Total:", total)
```

Resultado esperado:

```text
Total: 40
```

Ainda não temos um programa completo, mas já conseguimos desenvolver,
compreender e testar uma parte dele.

Experimente perguntar:

> Ajude-me a dividir meu projeto em pequenas responsabilidades. Quero
> desenvolver e testar uma parte de cada vez, sem criar complexidade
> desnecessária.

Essa estratégia é conhecida como decomposição de problemas.

[Aprenda mais sobre decomposição](logic/07-decomposition.md).

## Desenvolva uma parte de cada vez

Podemos utilizar esta sequência como referência:

```text
Ideia
  |
Entender o problema
  |
Dividir responsabilidades
  |
Desenvolver uma pequena parte
  |
Entender e testar
  |
Decidir o próximo passo
```

Não precisamos seguir uma sequência rígida. Durante o desenvolvimento, podemos
descobrir novas possibilidades e rever nossas decisões.

O importante é compreender aquilo que estamos construindo.

## A IA conhece a Hurtip?

Não necessariamente.

A Hurtip é uma linguagem experimental. Uma ferramenta de IA pode não conhecer
sua sintaxe, funcionalidades ou limitações.

Por isso, forneça contexto:

- Documentação da linguagem.
- Objetivo do projeto.
- Código e estrutura dos arquivos.
- Mensagens de erro.
- Decisões tomadas durante o desenvolvimento.

Você pode utilizar este prompt:

> Estou desenvolvendo um projeto com a linguagem Hurtip. Utilize a documentação
> que vou fornecer como referência. Não invente funções, bibliotecas ou recursos
> que não estejam documentados.
>
> Caso algum recurso necessário ainda não exista, explique a limitação e
> apresente alternativas. Quero compreender as decisões tomadas durante o
> desenvolvimento.

Documentação disponível:

- [Referência da linguagem](../language-reference.md).
- [Recursos implementados](../features.md).
- [Sistema de módulos e bibliotecas](../modules.md).

Fornecer contexto ajuda, mas não garante respostas corretas.

## E se a IA estiver errada?

A IA pode sugerir códigos incorretos, interpretar mal um problema ou utilizar
recursos inexistentes.

Antes de aceitar uma solução, procure compreender:

- Por que essa abordagem foi escolhida?
- Existe uma solução mais simples?
- Quais são suas limitações?
- Como podemos verificar seu funcionamento?

Consulte a documentação, execute o código e compare os resultados.

Você pode discordar de uma sugestão e explorar outro caminho.

A decisão continua sendo sua.

## Funcionar é suficiente?

Imagine que desenvolvemos uma função para somar dois números:

```hurtip
function sum(a, b) {
    return a + b
}

view(sum(10, 5))
view(sum(0, 0))
view(sum(-5, 10))
view(sum(2.5, 1.5))
```

Antes de executar, tente descobrir os resultados.

| Entrada   | Resultado esperado |
| --------- | -----------------: |
| 10 e 5    |                 15 |
| 0 e 0     |                  0 |
| -5 e 10   |                  5 |
| 2.5 e 1.5 |                  4 |

Testar apenas uma situação não garante que nossa função esteja correta em todas
as outras.

Experimente perguntar:

> Quais situações ainda não considerei ao testar essa função? Explique o que
> cada teste pode ajudar a verificar.

## Prompts para explorar

Um prompt é uma instrução ou pergunta que fornecemos à IA.

Não existe uma fórmula obrigatória. Você pode conversar naturalmente e adaptar
suas perguntas.

| Quero...             | Posso perguntar...                                    |
| -------------------- | ----------------------------------------------------- |
| Entender um conceito | Explique com um exemplo prático.                      |
| Explorar uma ideia   | Quais possibilidades podemos investigar?              |
| Resolver um problema | Como podemos dividi-lo em partes menores?             |
| Aprender lógica      | Faça perguntas que me ajudem a encontrar uma solução. |
| Organizar código     | Quais responsabilidades podemos separar?              |
| Investigar um erro   | Ajude-me a compreender sua causa.                     |
| Testar um programa   | Quais situações ainda não considerei?                 |
| Avaliar uma solução  | Existe uma abordagem mais simples?                    |

[Explore outras maneiras de utilizar a IA](using-ai.md).

## Um desafio para você

Volte ao jogo de perguntas e respostas que desenvolvemos anteriormente.

Imagine que queremos adicionar níveis de dificuldade.

Antes de solicitar código, pense:

- Como o jogador escolherá a dificuldade?
- O que mudará entre os níveis?
- Como funcionará a pontuação?

Compartilhe suas ideias com a IA:

> Quero adicionar níveis de dificuldade ao meu jogo desenvolvido em Hurtip.
> Ajude-me a explorar diferentes possibilidades antes de escrever código.

Escolha uma abordagem, desenvolva uma pequena parte e teste o resultado.

Você não precisa aceitar todas as sugestões.

O projeto é seu.

## Nem toda resposta precisa vir da IA

Também podemos consultar documentações, explorar outros projetos e conversar com
pessoas.

Durante seus experimentos, talvez você encontre um problema, desenvolva uma
função interessante ou perceba que alguma biblioteca poderia oferecer novos
recursos.

Compartilhe essas descobertas com a comunidade.

Com o apoio da documentação, da IA e de outros colaboradores, seu aprendizado
poderá gerar uma contribuição real para a Hurtip.

Não precisa saber programar para ter algo a acrescentar.

## Experimente do seu jeito

Escolha um projeto ou uma funcionalidade que gostaria de desenvolver.

Entenda o problema, explore possibilidades, desenvolva pequenas partes, teste e
compartilhe suas descobertas.

Se precisar de ideias, explore:

- [Lógica de programação](logic/README.md).
- [Desafios de raciocínio lógico](logic/09-challenges.md).
- [Do raciocínio ao código](logic/10-from-logic-to-code.md).

A IA é uma ferramenta de apoio. O conhecimento que você desenvolve durante o
processo é seu.

Na próxima etapa, vamos descobrir como investigar problemas quando alguma coisa
não funciona.

---

**Explore. Questione. Experimente. Construa. Compartilhe.**

**Etapa anterior:** [Vamos criar algo?](02-first-program.md).

**Próxima etapa:** [E quando o código não funciona?](04-debugging.md).

[Voltar ao guia de aprendizado](README.md).
