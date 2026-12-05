# 02 — Vamos criar algo?

Na etapa anterior, você preparou seu computador e executou seu primeiro código
em Hurtip.

Mas o que podemos fazer além de exibir uma mensagem no terminal?

Podemos criar jogos, ferramentas, automatizar tarefas, resolver problemas ou
simplesmente experimentar alguma ideia que apareceu pelo caminho.

Vamos descobrir algumas dessas possibilidades.

## Algumas linhas, várias possibilidades

Você provavelmente já conhece isso:

```hurtip
view("Olá, mundo!")
```

A função `view()` exibe informações no terminal.

Mas e se adicionarmos outras mensagens?

```hurtip
view("Estou aprendendo programação")
view("Este é meu primeiro programa")
view("O que posso criar com isso?")
```

Salve o arquivo e execute novamente.

Percebeu que as mensagens apareceram na mesma ordem em que foram escritas?

O computador está seguindo uma sequência de instruções.

Experimente mudar essa ordem, adicionar mensagens ou remover alguma linha.

Antes de executar, tente imaginar o que vai acontecer.

## E se precisarmos guardar alguma informação?

Imagine que estamos criando um programa que precisa utilizar seu nome em
diferentes momentos.

Poderíamos escrever o nome várias vezes, mas existe uma maneira mais
interessante de fazer isso.

```hurtip
create name = "Maria"

view(name)
```

Acabamos de criar uma variável.

Uma variável permite guardar uma informação para utilizá-la em outras partes do
programa.

Vamos olhar cada parte desse código:

| Elemento     | O que faz?                        |
| ------------ | --------------------------------- |
| `create`     | Cria uma variável.                |
| `name`       | É o nome que escolhemos para ela. |
| `=`          | Atribui um valor à variável.      |
| `"Maria"`    | É a informação armazenada.        |
| `view(name)` | Exibe essa informação.            |

Troque Maria pelo seu nome.

Agora vamos guardar mais algumas informações:

```hurtip
create name = "Maria"
create age = 25

view("Nome:", name)
view("Idade:", age)
```

Você pode escolher os nomes das suas variáveis.

Tente utilizar nomes que ajudem você e outras pessoas a entender o que está
sendo armazenado.

## Nem toda informação é igual

Um nome, uma temperatura e a resposta para uma pergunta podem representar
informações diferentes.

```hurtip
create name = "Maria"
create age = 25
create temperature = 23.5
create is_active = true
```

Aqui estamos trabalhando com diferentes tipos de valores.

| Tipo     | Exemplo           | Onde podemos utilizar?                           |
| -------- | ----------------- | ------------------------------------------------ |
| Texto    | `"Maria"`         | Nomes, mensagens e descrições.                   |
| Número   | `25` ou `23.5`    | Quantidades, medidas e cálculos.                 |
| Booleano | `true` ou `false` | Informações que representam verdadeiro ou falso. |

Percebeu que os textos estão entre aspas, mas os números não?

Experimente exibir cada variável utilizando `view()`.

Depois, tente executar:

```hurtip
view(10 + 5)
view("10" + "5")
```

Os resultados foram iguais?

O que você acha que aconteceu?

Essa diferença pode ajudar você a entender por que os tipos de valores são
importantes na programação.

## Podemos fazer cálculos?

Podemos.

Imagine que você queira criar uma ferramenta para calcular seus gastos,
acompanhar uma pontuação ou descobrir o preço total de uma compra.

Vamos começar com algumas operações:

```hurtip
create a = 10
create b = 5

view(a + b)
view(a - b)
view(a * b)
view(a / b)
```

Resultado esperado:

```text
15
5
50
2
```

Esses símbolos são chamados de operadores.

| Operador | O que faz?     |
| -------- | -------------- |
| `+`      | Adição.        |
| `-`      | Subtração.     |
| `*`      | Multiplicação. |
| `/`      | Divisão.       |

Também podemos guardar o resultado de um cálculo:

```hurtip
create price = 20
create quantity = 3

create total = price * quantity

view("Total:", total)
```

Resultado esperado:

```text
Total: 60
```

Agora imagine que você precisa calcular o preço de cinco produtos que custam 12
reais cada.

O que precisaria mudar nesse código?

Experimente.

Você acabou de conhecer uma parte da lógica que poderia existir dentro de uma
ferramenta de controle financeiro, por exemplo.

## E se o programa conversasse com você?

Até agora, todas as informações estavam escritas diretamente no código.

Mas podemos criar programas que recebem informações enquanto estão sendo
executados.

Para isso, temos a função `read()`.

```hurtip
create name = read("Digite seu nome: ")

view("Olá,", name)
```

Execute o programa.

Ele vai aguardar que você digite alguma coisa e pressione Enter.

```text
Digite seu nome: Maria
Olá, Maria
```

Agora o resultado depende de quem está utilizando o programa.

Vamos explorar isso um pouco mais:

```hurtip
create name = read("Qual é seu nome? ")
create city = read("Onde você mora? ")
create hobby = read("O que você gosta de fazer? ")

view("Nome:", name)
view("Cidade:", city)
view("Hobby:", hobby)
```

Que outras perguntas você poderia adicionar?

Talvez esse seja o começo de um cadastro, um personagem interativo ou algum
projeto que ainda nem imaginamos.

Uma coisa importante: `read()` sempre retorna texto, mesmo quando você digita um
número.

Quando precisarmos realizar cálculos com esses valores, será necessário
convertê-los para números.

## Como um programa toma decisões?

Imagine que queremos criar um jogo de perguntas e respostas.

O programa precisa descobrir se a pessoa acertou ou errou.

Como podemos fazer isso?

```hurtip
create answer = read("Qual é o resultado de 5 + 5? ")

if (answer == "10") {
    view("Resposta correta!")
} else {
    view("Tente novamente!")
}
```

Aqui estamos utilizando uma estrutura condicional.

Basicamente, estamos dizendo ao programa:

- Se a resposta for igual a `"10"`, faça uma coisa.
- Caso contrário, faça outra.

O `if` verifica uma condição.

O `==` compara dois valores.

O `else` define o que acontece quando a condição é falsa.

Estamos comparando a resposta com `"10"` entre aspas porque `read()` retorna
texto.

Experimente responder corretamente e depois fornecer uma resposta diferente.

Agora pense em outras situações nas quais um programa precisaria tomar decisões.

Um jogo? Uma ferramenta de segurança? Um sistema de pontuação?

A mesma lógica pode aparecer em projetos completamente diferentes.

## Precisamos escrever a mesma coisa várias vezes?

Imagine que queremos exibir os números de 1 até 5.

Poderíamos fazer isso:

```hurtip
view(1)
view(2)
view(3)
view(4)
view(5)
```

Mas e se precisássemos exibir mil números?

Existe uma maneira de repetir instruções sem escrever todas elas manualmente.

```hurtip
create counter = 1

while (counter <= 5) {
    view(counter)
    counter = counter + 1
}
```

Resultado esperado:

```text
1
2
3
4
5
```

Isso é uma estrutura de repetição, também conhecida como loop.

O programa começa com o número 1, exibe esse número, adiciona uma unidade e
verifica novamente a condição.

Quando o contador ultrapassa 5, a repetição termina.

Agora experimente:

- Alterar o limite para 10.
- Começar a contagem em outro número.
- Adicionar 2 em vez de 1 a cada repetição.

Antes de executar, tente prever o resultado.

Cuidado ao modificar a condição ou o contador. Se a condição nunca deixar de ser
verdadeira, o programa poderá continuar executando indefinidamente.

## E quando nosso código começa a crescer?

Conforme criamos programas maiores, algumas partes do código podem começar a se
repetir.

Também podemos perceber que determinadas instruções possuem uma responsabilidade
específica.

É aqui que entram as funções.

```hurtip
function greet(name)
{
    view("Olá,", name)
}

greet("Maria")
greet("Pedro")
```

Resultado esperado:

```text
Olá, Maria
Olá, Pedro
```

Criamos uma função chamada `greet`.

Sempre que chamamos essa função, ela executa as instruções que estão dentro dela
utilizando o nome que fornecemos.

Também podemos criar funções que devolvem resultados:

```hurtip
function sum(a, b)
{
    return a + b
}

create result = sum(10, 5)

view(result)
```

Resultado esperado:

```text
15
```

O `return` devolve o resultado da função para quem a chamou.

Experimente modificar essa função para realizar uma multiplicação.

Você consegue imaginar outras tarefas que poderiam ser organizadas em funções?

## E se dividirmos o problema?

Antes de escrever código, podemos pensar sobre o problema que queremos resolver.

Imagine que precisamos criar uma ferramenta que calcula o preço total de uma
compra.

Quais tarefas esse programa precisa realizar?

Podemos pensar em três:

1. Obter as informações.
2. Calcular o valor total.
3. Exibir o resultado.

Em vez de pensar no programa inteiro de uma vez, podemos trabalhar em pequenas
partes.

```hurtip
function calculateTotal(price, quantity)
{
    return price * quantity
}

function showResult(total)
{
    view("Valor total:", total)
}

create price = 15
create quantity = 4

create total = calculateTotal(price, quantity)

showResult(total)
```

Resultado esperado:

```text
Valor total: 60
```

Uma função realiza o cálculo.

A outra apresenta o resultado.

As informações são definidas fora dessas funções.

Essa maneira de pensar faz parte do pensamento modular.

Separar responsabilidades pode ajudar você a entender o código, encontrar
problemas e desenvolver novas funcionalidades.

Mas não precisamos criar uma função para absolutamente tudo.

A organização deve facilitar nosso trabalho, não criar complexidade
desnecessária.

Esse raciocínio também pode ser utilizado em problemas que não envolvem
programação.

## Vamos juntar algumas coisas?

Até aqui, descobrimos como guardar informações, realizar cálculos, receber
respostas, tomar decisões e criar funções.

Que tal utilizar alguns desses conhecimentos para construir um pequeno jogo?

Nossa ideia é criar um programa de perguntas e respostas.

Antes de escrever o código, vamos pensar no que ele precisa fazer:

- Apresentar uma pergunta.
- Receber uma resposta.
- Verificar se a resposta está correta.
- Atualizar a pontuação.
- Exibir o resultado final.

Já temos uma direção.

Crie um arquivo chamado `quiz.hurtip`.

```hurtip
function ask(question, expected)
{
    create answer = read(question)

    if (answer == expected) {
        view("Resposta correta!")
        return 1
    } else {
        view("Resposta incorreta!")
        return 0
    }
}

create score = 0

view("Bem-vindo ao jogo de perguntas!")

score = score + ask("Quanto é 2 + 2? ", "4")
score = score + ask("Quanto é 5 * 3? ", "15")
score = score + ask("Quanto é 10 - 4? ", "6")

view("Pontuação final:", score)
```

Execute:

```bash
./build/hurtip quiz.hurtip
```

Se o arquivo estiver em outro diretório, ajuste o caminho utilizado no comando.

Agora jogue.

A função `ask()` recebe uma pergunta e a resposta esperada.

Ela apresenta a pergunta, verifica a resposta e devolve uma pontuação.

A variável `score` guarda os pontos acumulados durante o jogo.

Conseguimos reunir vários conceitos em um único programa.

Não precisa entender tudo de primeira.

Volte aos exemplos anteriores, investigue cada parte e experimente modificar o
código.

## Agora o projeto é seu

Temos uma primeira versão funcionando, mas não precisamos parar por aqui.

O que você gostaria de mudar?

Algumas possibilidades:

- Adicionar novas perguntas.
- Criar perguntas sobre algum assunto que você conhece.
- Alterar o sistema de pontuação.
- Criar diferentes níveis de dificuldade.
- Exibir mensagens diferentes dependendo do resultado.
- Criar uma função responsável pela mensagem final.

Escolha algo que desperte sua curiosidade.

Antes de pedir uma solução para a IA, tente pensar sobre o que precisa
acontecer.

Quais partes do programa precisam mudar?

Precisamos guardar alguma informação nova?

Uma função poderia ajudar?

Não precisa encontrar todas as respostas sozinho.

O importante é participar das decisões.

## Onde a IA entra nisso?

Imagine ter alguém disponível para explicar conceitos, apresentar possibilidades
e ajudar você a investigar problemas.

Podemos utilizar a inteligência artificial dessa maneira.

Mas você não precisa entregar todas as decisões para ela.

Experimente perguntar:

> Estou aprendendo programação com a Hurtip. Ajude-me a entender este código
> utilizando exemplos simples que eu possa executar e modificar.

Se quiser adicionar alguma funcionalidade:

> Quero adicionar uma funcionalidade ao meu programa. Ajude-me a entender o
> problema e identificar quais partes do código precisam mudar. Não reescreva
> todo o projeto. Quero participar das decisões.

Se encontrar um problema mais complexo:

> Ajude-me a dividir este problema em pequenas partes. Explique as
> possibilidades e me permita decidir como vamos desenvolver cada etapa.

Forneça a [documentação da Hurtip](../language-reference.md) para que a IA
conheça os recursos disponíveis na linguagem.

A IA também pode cometer erros, sugerir funcionalidades inexistentes ou criar
soluções mais complexas do que o necessário.

Questione as sugestões, execute o código e compare os resultados.

Você pode utilizar a IA para escrever código, mas também pode utilizá-la para
aprender a pensar sobre o código.

Vamos explorar isso com mais detalhes na próxima etapa.

## Ainda não sabe o que criar?

Não precisa ter uma grande ideia.

Talvez você conheça algum problema no seu trabalho, nos estudos, em casa ou em
alguma atividade que gosta de fazer.

Esse problema pode ser o começo de um projeto.

Aqui estão algumas possibilidades:

| Projeto               | O que podemos explorar? |
| --------------------- | ----------------------- |
| Calculadora           | Operações matemáticas.  |
| Jogo de perguntas     | Condições e funções.    |
| Tabuada               | Repetições e cálculos.  |
| Conversor de medidas  | Funções e operações.    |
| Gerador de mensagens  | Textos e variáveis.     |
| Controle de pontuação | Variáveis e condições.  |

Você também pode combinar ideias ou modificar algum programa existente.

As possibilidades não precisam surgir todas agora.

Às vezes, uma pequena experiência desperta a curiosidade necessária para começar
algo completamente diferente.

## Você também tem algo a acrescentar

Talvez você esteja começando na programação, mas já tenha conhecimentos em
outras áreas.

Matemática, música, eletrônica, design, mecânica ou qualquer outra coisa que
faça parte da sua experiência.

Esses conhecimentos podem ajudar você a identificar problemas e imaginar
soluções que outras pessoas ainda não consideraram.

Você não precisa saber programar para compartilhar uma ideia.

Encontrou algo interessante? Percebeu uma dificuldade? Imaginou uma
funcionalidade que poderia existir na Hurtip?

Compartilhe com a comunidade.

Uma pergunta, uma observação ou um pequeno experimento também podem ser o começo
de uma contribuição.

## O que você já consegue fazer?

Nesta etapa, exploramos:

- Variáveis e tipos de valores.
- Operações matemáticas.
- Entrada e saída de informações.
- Estruturas condicionais.
- Repetições.
- Funções.
- Pensamento lógico e modular.
- Desenvolvimento de um pequeno projeto.

Mais importante do que memorizar essas instruções é perceber como podemos
combinar diferentes recursos para resolver problemas.

Experimente utilizar o que aprendeu em alguma ideia sua.

Não precisa esperar até saber tudo para começar.

## Quer explorar mais?

- [Referência da linguagem](../language-reference.md)
- [Recursos implementados](../features.md)
- [Entrada e saída de dados](../features/console-io.md)
- [Sistema de módulos e bibliotecas](../modules.md)

---

**Etapa anterior:** [Por onde começar?](01-getting-started.md)

**Próxima etapa:** [Aprendendo e criando com IA](03-learning-with-ai.md)

[Voltar ao guia para iniciantes](README.md)
