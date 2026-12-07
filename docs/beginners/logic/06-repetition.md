# Identificando padrões e repetições

Imagine que você precisa lavar dez pratos.

Você não precisa criar um conjunto diferente de instruções para cada prato.
Basta repetir as mesmas instruções até terminar.

Na programação, chamamos esse processo de repetição (_loop_).

## Repetindo uma quantidade de vezes — FOR

Imagine que você precisa entregar cinco cartas.

Podemos organizar nossas instruções:

1. Pegar uma carta.
2. Entregar a carta.
3. Repetir o processo até entregar as cinco cartas.

Nesse caso, sabemos antecipadamente quantas vezes precisamos executar essas
instruções.

Na Hurtip, podemos utilizar `for`:

```hurtip
// Entregar cinco cartas
for (create carta = 1; carta <= 5; ++carta) {
    view("Entregando carta", carta)
}
```

Observe as três partes da instrução:

| Expressão          | Significado                                         |
| ------------------ | --------------------------------------------------- |
| `create carta = 1` | Comece pela carta número 1.                         |
| `carta <= 5`       | Continue enquanto o número da carta for 5 ou menor. |
| `++carta`          | Passe para a próxima carta, somando 1 ao número.    |

Utilizamos ++carta quando precisamos aumentar um valor de 1 em 1. Isso é útil
para contar objetos, avançar para o próximo item de uma lista ou controlar
quantas vezes uma instrução será repetida.

A cada repetição, o valor de `carta` aumenta até que a condição deixe de ser
verdadeira.

Experimente alterar o número de cartas para dez.

Você precisou escrever novas instruções para cada carta?

<!-- discovery:logic-repetition-01 -->

## Repetindo enquanto uma condição for verdadeira — WHILE

Agora imagine que você precisa lavar todos os pratos que estão na pia.

Sua tarefa termina quando não houver mais pratos sujos, independentemente da
quantidade inicial.

Na Hurtip, podemos utilizar `while`:

```hurtip
// Quantidade inicial de pratos sujos
create pratosSujos = 10

// Repetir enquanto existirem pratos sujos
while (pratosSujos > 0) {
    view("Lavando um prato")
    pratosSujos = pratosSujos - 1
}

view("Todos os pratos foram lavados")
```

O operador `while` representa a ideia de **enquanto**.

A cada repetição, diminuímos a quantidade de pratos sujos. Quando a quantidade
chega a zero, a condição deixa de ser verdadeira e a repetição termina.

Nesse exemplo, utilizamos uma quantidade inicial para simular a situação, mas a
regra de encerramento continua sendo a mesma para qualquer quantidade.

## Como outras linguagens representam repetições?

Assim como acontece com as variáveis e os operadores lógicos, cada linguagem
possui sua própria maneira de escrever estruturas de repetição.

Observe como podemos repetir uma instrução cinco vezes:

| Linguagem  | Estrutura de repetição           |
| ---------- | -------------------------------- |
| Python     | `for i in range(5):`             |
| JavaScript | `for (let i = 0; i < 5; i++)`    |
| C++        | `for (int i = 0; i < 5; i++)`    |
| Hurtip     | `for (create i = 0; i < 5; ++i)` |

Esses exemplos representam apenas o início de cada estrutura.

A sintaxe muda, mas o objetivo permanece o mesmo: repetir uma sequência de
instruções.

Utilizar nomes de variáveis em inglês é uma convenção amplamente adotada.
Continuaremos utilizando nomes em português nos exemplos didáticos para
facilitar nossa compreensão.

## E se precisássemos visitar cem mercados?

Lembra da nossa história do suco de laranja?

Imagine que existem cem mercados e precisamos procurar o produto até
encontrá-lo.

Precisaríamos escrever cem conjuntos de instruções?

Podemos reutilizar uma mesma sequência:

1. Visitar um mercado.
2. Procurar o produto.
3. Encerrar a busca se encontrar.
4. Caso contrário, visitar o próximo mercado.
5. Encerrar a busca se não houver mais mercados.

Agora imagine que encontramos o suco no terceiro mercado.

Precisamos visitar os outros 97?

Não. Nosso objetivo já foi alcançado.

Na Hurtip, podemos utilizar `break` para interromper uma repetição antes que sua
condição deixe de ser verdadeira.

```hurtip
// Simular uma busca em cem mercados
for (create mercado = 1; mercado <= 100; ++mercado) {
    view("Visitando mercado", mercado)

    // Simular que o produto foi encontrado no terceiro mercado
    if (mercado == 3) {
        view("Produto encontrado")
        break
    }
}
```

Nesse exemplo, simulamos que o produto está disponível no terceiro mercado.

O `break` encerra a repetição, evitando que o programa continue realizando
verificações desnecessárias.

Cada instrução executada possui um custo. Dependendo do problema, esse custo
pode envolver tempo, processamento, energia ou outros recursos.

Uma boa solução não precisa apenas funcionar. Também podemos investigar se
existem maneiras mais eficientes de alcançar o mesmo resultado.

## Quando a repetição termina?

Imagine que você recebeu a instrução de encher um copo com água, mas ninguém
informou quando deveria parar.

Você continuaria colocando água mesmo depois de o copo estar cheio?

Na programação, podemos cometer um erro semelhante:

```hurtip
create pratosSujos = 10

// A quantidade de pratos nunca diminui
while (pratosSujos > 0) {
    view("Lavando um prato")
}
```

Como o valor de `pratosSujos` nunca muda, a condição permanece verdadeira.

Chamamos isso de repetição infinita (_infinite loop_).

Se executar esse exemplo no terminal, utilize `Ctrl + C` para interrompê-lo.

Nem toda repetição infinita é um erro. Alguns programas precisam continuar
funcionando até receberem uma instrução de encerramento.

O importante é compreender quando e por que uma repetição deve continuar ou
terminar.

## Experimente

### Desafio 01 — Organizando uma estante

Imagine que você precisa guardar dez livros em uma estante.

Crie uma repetição que apresente uma mensagem para cada livro guardado.

Depois, modifique suas instruções para organizar cinquenta livros.

### Desafio 02 — Procurando um produto

Imagine que você precisa visitar vinte mercados.

O produto está disponível no sétimo mercado.

Desenvolva instruções que encerrem a busca assim que o produto for encontrado.

Depois, imagine que nenhum mercado possui o produto.

Como seu programa deveria se comportar?

## Explore com a inteligência artificial

Apresente sua solução para uma inteligência artificial:

> Estou aprendendo sobre estruturas de repetição. Analise minhas instruções,
> identifique possíveis repetições infinitas e verificações desnecessárias.
> Ajude-me a melhorar minha solução sem entregar a resposta pronta.

Se quiser continuar praticando:

> Apresente desafios envolvendo for, while e condições de encerramento.
> Apresente um desafio por vez, aguarde minha resposta e aumente a dificuldade
> conforme eu evoluir. Utilize a documentação da Hurtip como referência para os
> exemplos em código.

Consulte a [referência da linguagem Hurtip](../../language-reference.md) sempre
que precisar.

## Antes de continuar

Aprendemos que podemos reutilizar uma sequência de instruções sem precisar
escrevê-la diversas vezes.

| Estrutura | Comportamento                                                           |
| --------- | ----------------------------------------------------------------------- |
| `for`     | Permite organizar repetições com inicialização, condição e atualização. |
| `while`   | Repete enquanto uma condição for verdadeira.                            |
| `break`   | Interrompe uma repetição.                                               |

Mas imagine que nosso programa começa a crescer.

Precisamos procurar produtos, verificar preços, calcular despesas e organizar
informações.

Será que precisamos manter todas essas instruções juntas?

No próximo capítulo, vamos descobrir como dividir problemas complexos em partes
menores.

---

[Anterior: Combinando condições lógicas](05-logical-operators.md) |
[Voltar ao módulo](README.md) |
[Próximo: Dividindo problemas em partes menores](07-decomposition.md)
