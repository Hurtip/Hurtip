# 05 — Criando código em algo reutilizável

Imagine que você desenvolveu uma função que resolveu um problema em seu
programa.

Algum tempo depois, começou outro projeto e percebeu que precisava resolver
exatamente o mesmo problema.

Precisamos escrever tudo novamente?

E se pudéssemos utilizar o código que já desenvolvemos?

E se outras pessoas também pudessem utilizá-lo?

É aqui que começamos a explorar o desenvolvimento de bibliotecas.

## Uma biblioteca pode começar com uma função

Você não precisa desenvolver centenas de funcionalidades para começar uma
biblioteca.

Vamos observar uma função simples:

```hurtip
function doubleValue(value)
{
    return value * 2
}

view(doubleValue(10))
```

Resultado esperado:

```text
20
```

Essa função possui uma responsabilidade: calcular o dobro de um número.

Mas ela não precisa existir apenas dentro desse programa.

Podemos separar essa funcionalidade em outro arquivo e utilizá-la em diferentes
projetos.

## Vamos organizar nosso projeto?

Até agora, trabalhamos principalmente com programas que possuem apenas um
arquivo.

Vamos experimentar uma organização diferente.

Crie uma pasta chamada `my-library` dentro do diretório da Hurtip.

Dentro dela, crie dois arquivos:

```text
my-library/
├── numbers.hurtip
└── main.hurtip
```

O arquivo `numbers.hurtip` será responsável por armazenar nossas funções.

O arquivo `main.hurtip` será nosso programa, responsável por utilizar essas
funções.

Você pode criar os arquivos utilizando seu editor de código.

Se preferir utilizar o terminal, execute os seguintes comandos a partir do
diretório da Hurtip:

```bash
mkdir -p my-library
touch my-library/numbers.hurtip
touch my-library/main.hurtip
```

Agora temos um pequeno espaço para experimentar.

## Nosso primeiro módulo

Abra o arquivo `numbers.hurtip` e escreva:

```hurtip
function doubleValue(value)
{
    return value * 2
}
```

Salve o arquivo.

Agora abra o arquivo `main.hurtip`:

```hurtip
load "numbers.hurtip" as numbers

view(numbers.doubleValue(10))
```

Execute o programa a partir do diretório da Hurtip:

```bash
./build/hurtip my-library/main.hurtip
```

Resultado esperado:

```text
20
```

Percebeu o que aconteceu?

A função está em outro arquivo, mas conseguimos utilizá-la normalmente.

Acabamos de carregar um módulo escrito em Hurtip.

## O que aconteceu nesse código?

Vamos observar esta instrução:

```hurtip
load "numbers.hurtip" as numbers
```

| Elemento           | O que faz?                                      |
| ------------------ | ----------------------------------------------- |
| `load`             | Carrega um arquivo Hurtip.                      |
| `"numbers.hurtip"` | Identifica o arquivo que queremos carregar.     |
| `as`               | Permite escolher um nome para acessar o módulo. |
| `numbers`          | É o nome que escolhemos.                        |

Esse nome também é conhecido como alias.

Agora podemos acessar a função utilizando:

```hurtip
numbers.doubleValue(10)
```

O nome `numbers` ajuda a identificar de onde vem a função que estamos
utilizando.

Experimente escolher outro alias:

```hurtip
load "numbers.hurtip" as n

view(n.doubleValue(10))
```

O arquivo continua sendo o mesmo.

Apenas escolhemos outra maneira de acessá-lo.

## E se adicionarmos outras funcionalidades?

Nossa biblioteca possui apenas uma função.

Que outras operações poderiam fazer parte dela?

Vamos adicionar algumas ao arquivo `numbers.hurtip`:

```hurtip
function doubleValue(value)
{
    return value * 2
}

function tripleValue(value)
{
    return value * 3
}

function square(value)
{
    return value * value
}
```

Agora podemos utilizar essas funções em `main.hurtip`:

```hurtip
load "numbers.hurtip" as numbers

view(numbers.doubleValue(5))
view(numbers.tripleValue(5))
view(numbers.square(5))
```

Resultado esperado:

```text
10
15
25
```

Cada função possui uma responsabilidade.

Podemos utilizar apenas aquela que precisamos, sem escrever novamente sua
implementação.

O que mais você gostaria de adicionar?

## Quem vai utilizar nossa biblioteca?

Até agora, estamos desenvolvendo funções para nós mesmos.

Mas imagine que outra pessoa encontrou nossa biblioteca e gostaria de
utilizá-la.

Ela conseguiria entender o que cada função faz?

Observe:

```hurtip
function x(a)
{
    return a * a
}
```

Agora compare com:

```hurtip
function square(value)
{
    return value * value
}
```

As duas funções realizam a mesma operação.

Mas qual delas ajuda você a compreender mais rapidamente o que está acontecendo?

Escolher nomes claros também faz parte do desenvolvimento.

Não estamos escrevendo código apenas para o computador.

Outras pessoas poderão ler, utilizar e modificar o que construímos.

Inclusive você, quando voltar ao projeto depois de algum tempo.

## Uma biblioteca precisa conversar com o usuário?

Imagine que queremos desenvolver uma função para calcular o preço total de uma
compra.

Poderíamos escrever:

```hurtip
function calculateTotal(price, quantity)
{
    view("Total:", price * quantity)
}
```

Essa função realiza o cálculo e exibe o resultado.

Mas e se outro programa precisar utilizar esse resultado em um novo cálculo?

Podemos experimentar outra abordagem:

```hurtip
function calculateTotal(price, quantity)
{
    return price * quantity
}
```

Agora quem utiliza a função pode decidir o que fazer com o resultado.

```hurtip
create total = calculateTotal(20, 3)

view("Total:", total)

create discount = total * 0.10

view("Desconto:", discount)
```

Nesse caso, separamos a responsabilidade de calcular da responsabilidade de
apresentar informações.

Isso permite utilizar a mesma função em diferentes situações.

Não significa que uma biblioteca nunca possa exibir informações.

Precisamos apenas pensar sobre a responsabilidade de cada funcionalidade.

## Vamos utilizar uma biblioteca da própria Hurtip?

Além dos módulos escritos em Hurtip, a linguagem também possui bibliotecas
nativas.

Podemos acessar essas bibliotecas utilizando `import`.

Experimente:

```hurtip
import "math" as math

view(math.sum(10, 5))
```

Resultado esperado:

```text
15
```

Existe uma diferença entre `load` e `import`.

| Instrução | Utilização                                             |
| --------- | ------------------------------------------------------ |
| `load`    | Carregar arquivos escritos em Hurtip.                  |
| `import`  | Importar bibliotecas nativas disponíveis na linguagem. |

Não precisamos modificar o interpretador da Hurtip para desenvolver nossa
primeira biblioteca.

Podemos começar utilizando a própria linguagem.

Se quiser explorar como esses mecanismos funcionam:

[Sistema de módulos e bibliotecas](../modules.md)

## Como sabemos se nossa biblioteca funciona?

Criamos uma função para calcular o quadrado de um número.

```hurtip
function square(value)
{
    return value * value
}
```

Mas será que ela funciona em diferentes situações?

Vamos adicionar outro arquivo ao nosso projeto:

```text
my-library/
├── numbers.hurtip
├── main.hurtip
└── tests.hurtip
```

Dentro de `tests.hurtip`, escreva:

```hurtip
load "numbers.hurtip" as numbers

view(numbers.square(5) == 25)
view(numbers.square(0) == 0)
view(numbers.square(-3) == 9)
view(numbers.square(2.5) == 6.25)
```

Execute:

```bash
./build/hurtip my-library/tests.hurtip
```

Cada comparação deverá representar um resultado verdadeiro.

Estamos comparando o resultado produzido pela função com aquilo que esperamos
receber.

Esses são pequenos testes.

Podemos organizar melhor a apresentação dos resultados:

```hurtip
load "numbers.hurtip" as numbers

function check(description, result, expected)
{
    if (result == expected) {
        view("PASS:", description)
    } else {
        view("FAIL:", description)
        view("Esperado:", expected)
        view("Recebido:", result)
    }
}

check("Número positivo", numbers.square(5), 25)
check("Zero", numbers.square(0), 0)
check("Número negativo", numbers.square(-3), 9)
check("Número decimal", numbers.square(2.5), 6.25)
```

Resultado esperado:

```text
PASS: Número positivo
PASS: Zero
PASS: Número negativo
PASS: Número decimal
```

Criamos uma pequena função para verificar os resultados.

Ela não é uma ferramenta completa de testes automatizados, mas já nos ajuda a
investigar o comportamento da biblioteca.

Experimente modificar a função `square()` e executar os testes novamente.

O que aconteceu?

## E se outra pessoa quiser utilizar o que criamos?

Imagine que alguém recebeu nossa biblioteca.

Essa pessoa precisa descobrir:

- Qual problema ela resolve?
- Quais funções estão disponíveis?
- Como podemos utilizá-las?
- Quais resultados devemos esperar?
- Existem limitações conhecidas?

Podemos reunir essas informações em um arquivo chamado `README.md`.

Nossa estrutura agora poderia ficar assim:

```text
my-library/
├── README.md
├── numbers.hurtip
├── main.hurtip
└── tests.hurtip
```

Não precisamos escrever uma documentação enorme.

Podemos começar explicando o propósito da biblioteca e apresentando alguns
exemplos.

Uma boa documentação ajuda outras pessoas a explorar aquilo que construímos.

## O que a IA pode fazer durante esse processo?

Podemos utilizar a inteligência artificial para explorar funcionalidades,
compreender problemas, revisar funções e identificar situações que ainda não
testamos.

Mas antes de pedir uma biblioteca completa, tente pensar no problema que
gostaria de resolver.

Experimente:

> Quero desenvolver uma biblioteca utilizando a linguagem Hurtip. Ajude-me a
> entender quais problemas ela poderia resolver. Vamos discutir suas
> responsabilidades antes de escrever código.

Depois de escolher uma direção:

> Ajude-me a desenvolver uma funcionalidade de cada vez. Quero compreender sua
> implementação, suas limitações e como podemos testar seu comportamento.

Durante a revisão:

> Analise esta função e apresente possíveis melhorias. Explique as vantagens e
> desvantagens de cada sugestão. Quero decidir quais mudanças serão realizadas.

Compartilhe a documentação da Hurtip com a IA.

Lembre-se de que ela pode sugerir funcionalidades que ainda não existem na
linguagem.

Consulte a documentação, questione as sugestões e execute os testes.

Você continua sendo responsável pelas decisões do projeto.

## Que biblioteca você gostaria de criar?

Talvez você já tenha alguma ideia.

Talvez ainda esteja explorando possibilidades.

Aqui estão algumas:

| Biblioteca           | O que podemos explorar?              |
| -------------------- | ------------------------------------ |
| Conversão de medidas | Temperatura, distância e unidades.   |
| Geometria            | Áreas, perímetros e distâncias.      |
| Jogos                | Pontuação, regras e cálculos.        |
| Finanças             | Descontos, porcentagens e operações. |
| Eletrônica           | Tensão, corrente e resistência.      |
| Música               | Frequências e relações entre notas.  |
| Estatística          | Médias e análise de valores.         |

Você não precisa escolher uma dessas ideias.

Pense em alguma coisa que conhece, alguma atividade que gosta de fazer ou algum
problema que já encontrou.

Seu conhecimento em outra área pode ser justamente o que torna sua biblioteca
interessante.

Comece com uma pequena funcionalidade.

Depois descubra o que mais faz sentido desenvolver.

## Não precisamos construir tudo do zero

Você também pode explorar bibliotecas que outras pessoas já desenvolveram.

Talvez exista uma funcionalidade que gostaria de utilizar, mas que ainda não foi
implementada.

Talvez você tenha encontrado uma maneira diferente de resolver algum problema.

Ou talvez tenha percebido que alguma documentação poderia ser mais clara.

Essas também são oportunidades de colaboração.

Você pode compartilhar sua ideia, conversar com os responsáveis pelo projeto e
investigar como poderia contribuir.

Não precisa começar desenvolvendo uma biblioteca inteira.

Uma única função pode ser sua primeira contribuição.

## Seu conhecimento pode resolver um problema nosso

Talvez você ainda esteja aprendendo programação, mas tenha experiência em
matemática, eletrônica, música, design, mecânica ou qualquer outra área.

Imagine que estamos desenvolvendo uma biblioteca relacionada a algum desses
assuntos.

Você pode conhecer uma solução que ainda não consideramos.

Mesmo que não saiba implementá-la, pode compartilhar sua ideia com a comunidade.

Outras pessoas poderão ajudar você a investigar e desenvolver essa
possibilidade.

E durante esse processo, você também poderá aprender programação.

Não precisa saber programar para ter algo a acrescentar.

## Explore o ecossistema da Hurtip

A Hurtip é um projeto open source.

Você pode explorar seu código, conhecer outros projetos, acompanhar discussões e
descobrir oportunidades de colaboração.

- [Organização Hurtip](https://github.com/Hurtip)
- [Repositório da linguagem](https://github.com/Hurtip/Hurtip)
- [Vector](https://github.com/Hurtip/vector)
- [Issues da Hurtip](https://github.com/Hurtip/Hurtip/issues)

Esses projetos também estão em desenvolvimento.

Existem problemas para investigar, ideias para discutir e funcionalidades que
ainda podem ser construídas.

Você pode participar dessa história.

## Um desafio para você

Escolha uma ideia de biblioteca.

Não precisa ser complexa ou completamente original.

Tente desenvolver uma primeira versão que possua:

- Um propósito definido.
- Pelo menos uma função reutilizável.
- Um programa que utilize essa função.
- Alguns testes.
- Uma pequena documentação.

Você pode utilizar a IA, consultar outros projetos e conversar com a comunidade
durante o desenvolvimento.

Mas tente compreender o que está construindo.

Você consegue explicar qual problema sua biblioteca resolve?

Consegue mostrar como outra pessoa poderia utilizá-la?

Consegue identificar alguma limitação?

Essas perguntas podem ajudar você a decidir o próximo passo.

## O que você já consegue construir?

Até aqui, exploramos como:

- Separar código em diferentes arquivos.
- Carregar módulos escritos em Hurtip.
- Utilizar aliases.
- Importar bibliotecas nativas.
- Desenvolver funções reutilizáveis.
- Separar responsabilidades.
- Testar funcionalidades.
- Documentar uma biblioteca.
- Identificar oportunidades de colaboração.

Talvez sua biblioteca ainda seja pequena.

Não tem problema.

Ela já pode ser o começo de algo que outras pessoas gostariam de explorar.

Na próxima etapa, vamos descobrir como compartilhar aquilo que construímos.

---

**Etapa anterior:** [E quando o código não funciona?](04-debugging.md)

**Próxima etapa:** [Compartilhando o que você criou](06-publishing.md)

[Voltar ao guia para iniciantes](README.md)
