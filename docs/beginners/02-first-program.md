# 02 — Vamos criar algo?

Agora que nosso computador está preparado, vamos colocar em prática o que
aprendemos.

Abra o VS Code e vamos experimentar algumas ideias.

## Criando nosso primeiro arquivo

Abra no VS Code a pasta onde você extraiu os arquivos da Hurtip.

Crie um arquivo chamado:

```text
primeiro.hurtip
```

A extensão `.hurtip` identifica nossos arquivos de código.

Escreva as seguintes instruções:

```hurtip
view("Estou aprendendo programação")
view("Este é meu primeiro programa")
view("O que posso criar com isso?")
```

Como já vimos, utilizamos `view()` para apresentar informações no terminal.

As mensagens serão apresentadas na mesma ordem em que escrevemos as instruções.

Salve o arquivo utilizando `Ctrl + S`.

### Como executar nosso código?

No VS Code, abra o menu **Terminal** e selecione **Novo Terminal**.

Se estiver utilizando Windows:

```powershell
.\hurtip.exe primeiro.hurtip
```

Se estiver utilizando Linux:

```bash
./hurtip primeiro.hurtip
```

Agora experimente alterar as mensagens, adicionar outras ou modificar sua ordem.

Antes de executar novamente, tente imaginar qual será o resultado.

## Vamos guardar algumas informações?

Lembra das variáveis que utilizamos durante os desafios de lógica?

Vamos utilizá-las novamente:

```hurtip
create name = "Maria"
create age = 25

view("Nome:", name)
view("Idade:", age)
```

Experimente substituir essas informações pelas suas.

Utilizamos nomes de variáveis em inglês porque essa é uma prática comum na
programação.

Mas você também pode utilizar nomes em português.

O importante é escolher nomes que ajudem a entender o código.

### Podemos guardar outras informações?

```hurtip
create name = "Maria"
create age = 25
create temperature = 23.5
create isActive = true
```

Aqui temos textos, números e valores booleanos.

Lembra da diferença entre eles?

Experimente executar:

```hurtip
view(10 + 5)
view("10" + "5")
```

Os resultados foram iguais?

Investigue o que aconteceu.

<!-- discovery:intro-first-program-01 -->

## Vamos fazer alguns cálculos?

Lembra da nossa calculadora de compras?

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

Agora tente acrescentar novas informações.

- Qual é o valor disponível para a compra?
- Quanto dinheiro vai sobrar?
- O valor da compra ultrapassa o orçamento?

Você já conhece as instruções necessárias para desenvolver essas
funcionalidades.

Consulte os capítulos anteriores caso precise.

## E se o programa conversasse com você?

Até agora, estamos escrevendo diretamente os valores das nossas variáveis.

Mas podemos permitir que outra pessoa informe esses valores.

Lembra da função `read()`?

```hurtip
create name = read("Qual é seu nome? ")
create city = read("Onde você mora? ")

view("Nome:", name)
view("Cidade:", city)
```

Execute o programa e responda às perguntas.

Agora experimente acrescentar outras:

- Qual é seu jogo favorito?
- O que você gosta de fazer?
- O que gostaria de aprender?

Lembre-se de que `read()` recebe informações como texto, mesmo quando digitamos
números.

[Relembre entrada, processamento e saída](logic/03-input-process-output.md).

## Vamos criar um jogo de perguntas?

Agora podemos reunir alguns dos conhecimentos que desenvolvemos até aqui.

Imagine um jogo que apresenta perguntas e verifica nossas respostas.

Crie um arquivo chamado `quiz.hurtip`.

Vamos começar com apenas uma pergunta:

```hurtip
create answer = read("Quanto é 5 + 5? ")

if (answer == "10") {
    view("Resposta correta!")
} else {
    view("Tente novamente!")
}
```

Como já vimos, utilizamos `if` e `else` para tomar decisões.

Estamos comparando a resposta com `"10"` porque `read()` retorna texto.

Execute o programa e experimente responder corretamente e incorretamente.

## Podemos adicionar uma pontuação?

Vamos criar uma variável para guardar os pontos do jogador.

```hurtip
create score = 0

create answer = read("Quanto é 5 + 5? ")

if (answer == "10") {
    view("Resposta correta!")
    score = score + 1
} else {
    view("Resposta incorreta!")
}

view("Pontuação:", score)
```

Quando o jogador acerta, acrescentamos um ponto à variável `score`.

O que aconteceria se acrescentássemos mais perguntas?

## E se quisermos criar várias perguntas?

Poderíamos escrever novamente todas as instruções para cada pergunta.

Mas lembra das funções?

Podemos reutilizar as mesmas instruções sem precisar escrevê-las várias vezes.

```hurtip
function ask(question, expected) {
    create answer = read(question)

    if (answer == expected) {
        view("Resposta correta!")
        return 1
    } else {
        view("Resposta incorreta!")
        return 0
    }
}
```

Nossa função recebe duas informações:

- `question`: a pergunta que será apresentada.
- `expected`: a resposta que esperamos receber.

Quando o jogador acerta, a função devolve `1`.

Quando erra, devolve `0`.

Agora podemos utilizar essa função para criar várias perguntas.

## Juntando nossas instruções

Vamos reunir tudo em um único programa:

```hurtip
function ask(question, expected) {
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

Salve e execute o arquivo `quiz.hurtip`.

No Windows:

```powershell
.\hurtip.exe quiz.hurtip
```

No Linux:

```bash
./hurtip quiz.hurtip
```

Você acabou de reunir variáveis, funções, condições, operações matemáticas e
entrada e saída de informações em um único programa.

Tudo aquilo que aprendemos separadamente começa a fazer sentido quando juntamos
as instruções.

## Agora o projeto é seu

O que você gostaria de acrescentar ao jogo?

- [ ] Adicionar novas perguntas.
- [ ] Criar perguntas sobre jogos, música ou tecnologia.
- [ ] Alterar o sistema de pontuação.
- [ ] Mostrar uma mensagem quando o jogador acertar tudo.
- [ ] Criar níveis de dificuldade.
- [ ] Permitir que o jogador tente novamente.

Escolha uma ideia e comece experimentando.

Antes de modificar o código, pense:

1. Quais informações preciso guardar?
2. Quais instruções preciso modificar?
3. Qual resultado espero encontrar?

Não precisa acrescentar tudo de uma vez.

## Algo não funcionou?

Lembra de quando aprendemos a investigar erros?

Observe o resultado, descubra qual parte do código pode estar causando o
problema e altere uma coisa de cada vez.

[Relembre como investigar erros](logic/08-logical-errors.md).

## Podemos criar com a ajuda da IA?

Experimente apresentar seu jogo para uma inteligência artificial:

> Estou desenvolvendo um jogo de perguntas utilizando a Hurtip. Quero
> acrescentar uma nova funcionalidade. Ajude-me a identificar quais instruções
> precisam mudar e explique o motivo. Quero participar das decisões e
> compreender o código que estou criando.

Forneça a [documentação da Hurtip](../language-reference.md) como referência.

Questione as sugestões, experimente e observe os resultados.

## Quer criar outra coisa?

Você não precisa continuar desenvolvendo o jogo de perguntas.

Pode explorar outras ideias:

| Projeto              | O que podemos utilizar? |
| -------------------- | ----------------------- |
| Calculadora          | Variáveis e operações.  |
| Tabuada              | Repetições e cálculos.  |
| Contador de pontos   | Variáveis e condições.  |
| Conversor de medidas | Funções e operações.    |
| Gerador de mensagens | Textos e variáveis.     |

Também pode recuperar algum dos projetos que imaginamos durante os capítulos de
lógica.

[Explore os desafios anteriores](logic/09-challenges.md).

## Continue criando

Teve uma ideia diferente?

Experimente.

Encontrou um problema?

Investigue.

Criou algo interessante?

Compartilhe com a comunidade.

Na próxima etapa, vamos explorar como utilizar a inteligência artificial para
desenvolver nossos projetos enquanto aprendemos programação.

---

[Anterior: Por onde começar?](01-getting-started.md) |
[Próximo: Aprendendo e criando com IA](03-learning-with-ai.md)
