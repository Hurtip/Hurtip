# 04 — E quando o código não funciona?

Você escreveu um código, executou e alguma coisa não aconteceu como esperava.

E agora?

Encontrar problemas faz parte da programação, independentemente do seu nível de
experiência.

Cada problema pode revelar alguma coisa que ainda não conhecemos.

Vamos aprender a investigar.

## O que aconteceu?

Observe:

```hurtip
create name = "Maria"

view(nam)
```

Criamos uma variável chamada `name`, mas tentamos acessar `nam`.

Para nós, pode parecer um pequeno erro de digitação. Para o computador, são dois
nomes diferentes.

Experimente executar esse código, observar a mensagem apresentada pela Hurtip e
corrigir o problema.

## O terminal pode estar tentando ajudar você

Quando encontrar uma mensagem de erro, procure identificar:

- Qual arquivo estava sendo executado?
- Existe alguma indicação de linha?
- O que a mensagem está informando?
- Em qual momento ocorreu o problema?

Nem sempre compreenderemos uma mensagem de erro imediatamente.

Podemos consultar a documentação, pesquisar ou utilizar a IA para investigar seu
significado.

## Nem todo problema apresenta uma mensagem de erro

Imagine que estamos calculando o total de uma compra:

```hurtip
create price = 20
create quantity = 3

create total = price + quantity

view("Total:", total)
```

Resultado:

```text
Total: 23
```

O programa executou normalmente, mas o resultado deveria ser 60.

O problema está na lógica utilizada. Precisamos multiplicar os valores:

```hurtip
create total = price * quantity
```

Um programa executar sem erros não significa que esteja funcionando
corretamente.

## Que tipo de problema encontramos?

| Tipo     | O que acontece?                                           |
| -------- | --------------------------------------------------------- |
| Sintaxe  | O código não respeita as regras da linguagem.             |
| Execução | Um problema ocorre durante a execução.                    |
| Lógica   | O programa executa, mas apresenta um resultado incorreto. |

Essas categorias ajudam a identificar por onde começar uma investigação.

[Explore os erros de lógica](logic/08-logical-errors.md).

## Vamos observar o que acontece dentro do programa?

Podemos utilizar `view()` para acompanhar os valores durante a execução.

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

Agora conseguimos observar cada mudança e identificar em qual etapa um
comportamento inesperado poderia acontecer.

Essa prática faz parte da depuração de código, também conhecida como debugging.

## Investigue uma parte de cada vez

Imagine que um programa possui várias funções e apresenta um resultado
incorreto.

Em vez de investigar tudo de uma vez, podemos testar uma pequena parte:

```hurtip
function calculateTotal(price, quantity) {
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

Estamos investigando apenas a função responsável pelo cálculo.

Se ela funciona nos casos testados, podemos investigar outras partes do
programa.

Essa estratégia está relacionada à
[decomposição de problemas](logic/07-decomposition.md).

Também procure realizar uma mudança de cada vez.

Se modificarmos várias partes simultaneamente, poderá ser difícil descobrir qual
alteração resolveu ou introduziu um problema.

## Vamos investigar um problema?

Observe:

```hurtip
create counter = 1

while (counter <= 5) {
    view(counter)
    counter = counter + 2
}
```

Nossa intenção é exibir todos os números de 1 até 5.

Antes de executar, pense:

- Qual é o valor inicial de `counter`?
- Quanto adicionamos a cada repetição?
- Quando a repetição termina?
- Quais números serão exibidos?

Execute, compare o resultado com sua expectativa e modifique apenas o
necessário.

Não precisa pedir uma solução imediatamente.

Experimente investigar.

## Onde a IA pode ajudar?

Em vez de simplesmente pedir que a IA corrija seu código, experimente:

> Estou aprendendo programação com a Hurtip. Ajude-me a compreender a causa
> deste problema antes de apresentar uma solução. Vamos investigar uma
> possibilidade de cada vez.

Compartilhe o código, a mensagem de erro e o comportamento esperado.

Se quiser tentar resolver sozinho:

> Apresente uma pequena pista e aguarde minha tentativa antes de mostrar a
> solução completa.

Quando a IA sugerir uma correção, procure compreender:

- O que foi modificado e por quê?
- A solução utiliza recursos disponíveis na Hurtip?
- Existe algum impacto em outras partes do programa?
- Como podemos verificar se o problema foi resolvido?

Consulte a documentação e teste as sugestões.

[Explore outras maneiras de utilizar a IA](using-ai.md).

## Vamos testar situações diferentes?

Observe esta função:

```hurtip
function doubleValue(value) {
    return value * 2
}

view(doubleValue(5))
view(doubleValue(0))
view(doubleValue(-5))
view(doubleValue(2.5))
```

Antes de executar, tente descobrir os resultados.

Estamos utilizando diferentes tipos de valores para investigar o comportamento
da mesma função.

| Entrada | Resultado esperado |
| ------- | -----------------: |
| 5       |                 10 |
| 0       |                  0 |
| -5      |                -10 |
| 2.5     |                  5 |

Conseguir o resultado correto em um único teste não garante que a função esteja
correta em todas as situações.

Que outros valores você gostaria de testar?

Esse hábito será importante quando começarmos a desenvolver bibliotecas.

## E se o problema estiver na própria Hurtip?

A Hurtip é experimental. Você poderá encontrar comportamentos inesperados,
limitações ou funcionalidades que ainda precisam ser desenvolvidas.

Nem todo problema estará necessariamente no seu código.

Se encontrar algo estranho, reúna algumas informações:

- O que estava tentando fazer?
- Qual código permite reproduzir o problema?
- Qual resultado esperava?
- Qual resultado recebeu?
- Qual versão da Hurtip estava utilizando?

Sempre que possível, tente reproduzir o problema com um exemplo pequeno.

[Compartilhe um problema com a Hurtip](https://github.com/Hurtip/Hurtip/issues).

Não precisa saber como corrigir um problema para ajudar a identificá-lo.

## Um caminho para investigar problemas

Podemos utilizar estas etapas como referência:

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

Não existe uma sequência obrigatória. Podemos voltar a qualquer etapa durante a
investigação.

O importante é compreender nossas decisões e seus resultados.

## Um desafio para você

Volte ao jogo de perguntas que desenvolvemos anteriormente.

Experimente:

- Responder de maneiras diferentes.
- Modificar a pontuação.
- Alterar alguma condição.
- Investigar comportamentos inesperados.

Tente identificar a causa de cada problema antes de solicitar uma solução.

Se descobrir alguma coisa interessante, compartilhe com a comunidade. Outra
pessoa pode estar enfrentando a mesma dificuldade.

## Quer explorar mais?

- [Investigando erros e possibilidades](logic/08-logical-errors.md).
- [Desafios de raciocínio lógico](logic/09-challenges.md).
- [Referência da linguagem](../language-reference.md).
- [Diagnósticos](../diagnostics.md).
- [Testes](../testing.md).
- [Issues da Hurtip](https://github.com/Hurtip/Hurtip/issues).

Encontrar um problema não significa que precisamos começar novamente.

Significa que temos alguma coisa para investigar.

Na próxima etapa, vamos descobrir como organizar código que poderá ser
reutilizado em diferentes programas.

---

**Explore. Questione. Experimente. Construa. Compartilhe.**

**Etapa anterior:** [Aprendendo e criando com IA](03-learning-with-ai.md).

**Próxima etapa:** [Criando código reutilizável](05-first-library.md).

[Voltar ao guia de aprendizado](README.md).
