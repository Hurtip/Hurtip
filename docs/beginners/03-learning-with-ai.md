# 03 — Aprendendo e criando com IA

Imagine ter alguém disponível para explicar conceitos, discutir ideias, ajudar a
investigar problemas e apresentar diferentes caminhos para construir alguma
coisa.

Podemos utilizar a inteligência artificial dessa maneira.

Mas existe uma diferença entre pedir para a IA criar um programa e aprender
programação enquanto criamos esse programa com ela.

É essa diferença que vamos explorar.

## Você não precisa saber tudo para começar

Talvez você tenha uma ideia, mas ainda não saiba como desenvolvê-la.

Talvez tenha encontrado um problema que parece complexo demais.

Ou talvez você ainda nem saiba o que gostaria de criar.

Podemos utilizar a IA para explorar essas possibilidades.

Experimente perguntar:

> Estou começando a aprender programação. Tenho interesse em música, eletrônica
> e tecnologia. Que pequenos projetos posso desenvolver enquanto aprendo lógica
> de programação?

Substitua esses interesses pelos seus.

O conhecimento que você já possui em outras áreas pode ser um ótimo ponto de
partida.

## Quem está tomando as decisões?

Imagine que queremos criar uma calculadora.

Poderíamos simplesmente pedir:

> Crie uma calculadora completa para mim.

Provavelmente receberíamos algum código.

Mas quais decisões foram tomadas durante o desenvolvimento?

Por que o código foi organizado daquela maneira?

Existiam outras possibilidades?

Agora experimente uma abordagem diferente:

> Quero desenvolver uma calculadora enquanto aprendo programação. Ajude-me a
> identificar o que precisamos construir, apresente as possibilidades e permita
> que eu participe das decisões.

Percebeu a diferença?

Nas duas situações podemos utilizar a IA para escrever código.

Mas, na segunda, também participamos do raciocínio e da construção do programa.

## Utilize a IA como um professor

Você pode pedir explicações, fazer perguntas e investigar um mesmo conceito de
diferentes maneiras.

Não entendeu uma explicação?

Peça outra.

```hurtip
create counter = 1

while (counter <= 5) {
    view(counter)
    counter = counter + 1
}
```

Imagine que você encontrou esse código, mas ainda não compreendeu como a
repetição funciona.

Experimente perguntar:

> Explique como esse código funciona utilizando uma situação do cotidiano.
> Depois, apresente um pequeno experimento que eu possa realizar para entender a
> repetição.

Você também pode pedir:

> Faça uma pergunta sobre esse código para verificar se compreendi seu
> funcionamento. Aguarde minha resposta antes de explicar.

Não precisamos utilizar a IA apenas para receber respostas.

Podemos utilizá-la para desenvolver nosso próprio raciocínio.

## Antes de escrever código, vamos entender o problema

Imagine que queremos criar um programa para organizar nossos gastos.

Antes de começar, podemos fazer algumas perguntas:

- Quais informações precisamos armazenar?
- Como vamos receber essas informações?
- Precisamos realizar algum cálculo?
- O que queremos apresentar no final?

Ainda não escrevemos nenhuma linha de código.

Mesmo assim, já estamos trabalhando com lógica de programação.

Experimente compartilhar sua ideia com a IA:

> Quero criar um programa para organizar meus gastos. Antes de escrever código,
> ajude-me a entender o problema. Faça perguntas sobre o que quero construir e
> apresente diferentes possibilidades.

Não tenha pressa para chegar ao código.

Entender o problema também faz parte do desenvolvimento.

## Um problema grande pode esconder vários problemas pequenos

Vamos continuar com a ideia de organizar gastos.

Podemos dividir o programa em algumas responsabilidades:

1. Receber informações sobre os gastos.
2. Armazenar os valores.
3. Calcular o total.
4. Apresentar o resultado.

Agora temos problemas menores para investigar.

Podemos começar apenas pelo cálculo:

```hurtip
function calculateTotal(first, second)
{
    return first + second
}

create total = calculateTotal(25, 15)

view("Total:", total)
```

Ainda não temos um programa completo para organizar gastos.

Mas já temos uma pequena parte que podemos compreender, executar, modificar e
testar.

Experimente perguntar:

> Ajude-me a dividir meu projeto em pequenas responsabilidades. Quero
> desenvolver e testar uma parte de cada vez, sem criar uma estrutura mais
> complexa do que o necessário.

Essa maneira de pensar pode ajudar você a lidar com problemas que inicialmente
pareciam difíceis demais.

## Desenvolva uma parte de cada vez

Quando temos uma ideia, é fácil querer construir tudo de uma vez.

Mas podemos experimentar outro caminho.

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

Não precisamos seguir uma sequência rígida.

Durante o desenvolvimento, podemos descobrir novas possibilidades, mudar
decisões ou voltar a uma etapa anterior.

O importante é compreender o que estamos construindo.

## A IA conhece a Hurtip?

Não necessariamente.

A Hurtip é uma linguagem experimental que está em desenvolvimento.

Uma ferramenta de IA pode não conhecer sua sintaxe, seus recursos ou suas
limitações.

Por isso, é importante fornecer contexto.

Você pode compartilhar:

- A documentação oficial da Hurtip.
- Os recursos disponíveis na linguagem.
- O código que está desenvolvendo.
- A estrutura do seu projeto.
- As mensagens de erro que encontrou.

Experimente utilizar este prompt:

> Estou desenvolvendo um projeto com a linguagem Hurtip. Utilize a documentação
> que vou fornecer como referência. Não invente funções, bibliotecas ou recursos
> que não estejam documentados.
>
> Caso algum recurso necessário ainda não exista, explique essa limitação e
> apresente possibilidades para lidar com ela.
>
> Quero compreender as decisões tomadas durante o desenvolvimento.

Você pode encontrar informações sobre a linguagem aqui:

- [Referência da linguagem](../language-reference.md)
- [Recursos implementados](../features.md)
- [Sistema de módulos e bibliotecas](../modules.md)

Fornecer contexto não garante que todas as respostas estarão corretas.

Continue questionando e testando.

## E se a IA estiver errada?

A inteligência artificial pode sugerir códigos incorretos, interpretar um
problema de maneira diferente ou utilizar recursos que não existem.

Por isso, não precisamos aceitar a primeira resposta.

Imagine que a IA apresentou uma solução que você não compreendeu.

Experimente perguntar:

> Por que você escolheu essa abordagem? Existe uma maneira mais simples de
> resolver o mesmo problema? Quais são as vantagens e limitações de cada
> possibilidade?

Compare as respostas.

Consulte a documentação.

Execute o código.

Observe o resultado.

Você também pode discordar de uma sugestão e explorar outro caminho.

A decisão continua sendo sua.

## Funcionar é suficiente?

Imagine que criamos uma função para somar dois números.

```hurtip
function sum(a, b)
{
    return a + b
}

view(sum(10, 5))
```

O resultado esperado é `15`.

Mas será que isso é suficiente para saber se nossa função funciona como
esperamos?

Vamos experimentar outros valores:

```hurtip
view(sum(0, 0))
view(sum(-5, 10))
view(sum(2.5, 1.5))
```

Antes de executar, tente imaginar os resultados.

Agora compare suas expectativas com o que apareceu no terminal.

Você acabou de explorar uma ideia importante no desenvolvimento de software:
testar diferentes situações.

Também podemos utilizar a IA para investigar possibilidades:

> Quais situações ainda não considerei ao testar essa função? Apresente alguns
> exemplos e explique o que cada um pode ajudar a verificar.

Não precisamos testar apenas o caminho em que tudo funciona.

Também podemos investigar situações inesperadas.

## Vamos experimentar com o projeto anterior?

Na etapa anterior, criamos um pequeno jogo de perguntas e respostas.

Agora podemos utilizar a IA para explorar novas funcionalidades.

Imagine que queremos adicionar diferentes níveis de dificuldade.

Antes de pedir código, pense:

- Como a pessoa escolheria a dificuldade?
- O que mudaria entre os níveis?
- As perguntas seriam diferentes?
- A pontuação continuaria sendo a mesma?

Compartilhe suas ideias com a IA.

> Tenho um jogo de perguntas desenvolvido em Hurtip e quero adicionar níveis de
> dificuldade.
>
> Ajude-me a explorar diferentes maneiras de implementar essa funcionalidade.
> Quero decidir como ela vai funcionar antes de começarmos a escrever código.

Escolha uma abordagem.

Desenvolva uma pequena parte.

Execute, teste e descubra o que ainda precisa mudar.

Você não precisa aceitar todas as sugestões.

O projeto é seu.

## Prompts para explorar

Um prompt é uma instrução ou pergunta que fornecemos à IA.

Não existe uma fórmula obrigatória.

Você pode conversar naturalmente, explicar o que está tentando fazer e
compartilhar suas dificuldades.

Aqui estão algumas possibilidades:

| Quero...             | Posso perguntar...                                               |
| -------------------- | ---------------------------------------------------------------- |
| Entender um conceito | Explique esse conceito com um exemplo que eu possa experimentar. |
| Explorar uma ideia   | Quais possibilidades podemos investigar a partir dessa ideia?    |
| Resolver um problema | Ajude-me a dividir esse problema em partes menores.              |
| Aprender lógica      | Faça perguntas que me ajudem a encontrar uma solução.            |
| Organizar meu código | Quais responsabilidades podemos separar nesse programa?          |
| Investigar um erro   | Ajude-me a entender a causa desse erro antes de corrigi-lo.      |
| Testar meu programa  | Quais situações ainda não considerei?                            |
| Avaliar uma solução  | Existe outra maneira de resolver esse problema?                  |

Adapte essas perguntas conforme sua necessidade.

Quanto mais você compreende o problema, mais interessante pode se tornar a
conversa.

## Nem toda resposta precisa vir da IA

A IA é uma ferramenta, mas não é nossa única fonte de conhecimento.

Podemos consultar documentação, explorar outros projetos, conversar com pessoas
e compartilhar nossas dúvidas com a comunidade.

Talvez alguém já tenha encontrado um problema parecido.

Talvez você tenha uma ideia que ninguém considerou.

Não importa se você está começando ou se já possui experiência.

Todos temos algo a acrescentar.

A comunidade da Hurtip também é um espaço para aprender com pessoas que possuem
conhecimentos diferentes dos nossos.

## O que você aprendeu pode fazer parte da Hurtip

Imagine que, durante seus experimentos, você percebeu que uma biblioteca poderia
ter uma nova função.

Você pode compartilhar essa ideia com a comunidade, discutir possibilidades e
investigar como ela poderia ser desenvolvida.

Com o apoio da documentação, da IA e de outros colaboradores, você poderá
trabalhar na sua própria implementação.

O resultado desse aprendizado pode ser uma contribuição real para a Hurtip.

Mas você não precisa esperar até saber programar para participar.

Uma ideia, uma pergunta, uma experiência ou um problema identificado também
podem ajudar a comunidade.

A Hurtip é open source.

Você pode aprender com ela e também participar da sua construção.

## Experimente do seu jeito

Escolha um pequeno projeto ou alguma funcionalidade que gostaria de desenvolver.

Utilize a IA durante o processo, mas tente participar de cada decisão.

- Entenda o problema.
- Explore diferentes possibilidades.
- Divida o problema em pequenas partes.
- Desenvolva e compreenda cada parte.
- Teste os resultados.
- Compartilhe suas descobertas.

Não precisa terminar tudo hoje.

Uma nova pergunta pode ser tão interessante quanto uma resposta.

## E quando alguma coisa não funciona?

Durante o desenvolvimento, vamos encontrar erros.

Alguns serão simples. Outros vão exigir investigação, experimentação e talvez a
ajuda de outras pessoas.

Na próxima etapa, vamos descobrir como lidar com essas situações e utilizar os
erros como oportunidades de aprendizado.

---

**Etapa anterior:** [Vamos criar algo?](02-first-program.md)

**Próxima etapa:** [E quando o código não funciona?](04-debugging.md)

[Voltar ao guia para iniciantes](README.md)
