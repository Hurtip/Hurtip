# 05 — Criando código reutilizável

Lembra das funções que criamos nos capítulos anteriores?

Imagine que você começou outro projeto e percebeu que precisava de uma função
que já havia criado.

Precisamos escrever tudo novamente?

E se outras pessoas também pudessem utilizar aquilo que desenvolvemos?

Vamos criar nossa primeira biblioteca.

## Uma biblioteca pode começar com uma função

Imagine que precisamos calcular o dobro de um número.

```hurtip
function doubleValue(value) {
    return value * 2
}

view(doubleValue(10))
```

Resultado:

```text
20
```

Já sabemos criar e utilizar funções.

Agora vamos descobrir como utilizar essa mesma função em diferentes arquivos e
projetos.

## Vamos organizar nossos arquivos?

Abra a pasta da Hurtip no VS Code.

Crie uma pasta chamada `my-library` e, dentro dela, crie dois arquivos:

- `numbers.hurtip`
- `main.hurtip`

Nossa pasta ficará assim:

```text
my-library/
├── numbers.hurtip
└── main.hurtip
```

O arquivo `numbers.hurtip` guardará nossas funções.

O arquivo `main.hurtip` utilizará essas funções.

## Carregando nosso primeiro módulo

No arquivo `numbers.hurtip`, escreva:

```hurtip
function doubleValue(value) {
    return value * 2
}
```

Agora, no arquivo `main.hurtip`, escreva:

```hurtip
load "numbers.hurtip" as numbers

view(numbers.doubleValue(10))
```

Salve os dois arquivos.

Abra o terminal do VS Code na pasta da Hurtip.

No Windows:

```powershell
.\hurtip.exe my-library/main.hurtip
```

No Linux:

```bash
./hurtip my-library/main.hurtip
```

Resultado esperado:

```text
20
```

Nossa função está em outro arquivo, mas conseguimos utilizá-la normalmente.

Acabamos de carregar nosso primeiro módulo.

## O que acabamos de fazer?

Observe esta instrução:

```hurtip
load "numbers.hurtip" as numbers
```

| Elemento           | O que faz?                                      |
| ------------------ | ----------------------------------------------- |
| `load`             | Carrega um arquivo Hurtip.                      |
| `"numbers.hurtip"` | Indica qual arquivo queremos carregar.          |
| `as`               | Permite escolher um nome para acessar o módulo. |
| `numbers`          | Nome que escolhemos.                            |

Esse nome também é conhecido como _alias_.

Podemos escolher outro nome:

```hurtip
load "numbers.hurtip" as n

view(n.doubleValue(10))
```

O arquivo continua sendo o mesmo. Apenas mudamos o nome utilizado para
acessá-lo.

## Vamos acrescentar novas funções?

Nossa biblioteca possui apenas uma função.

Que tal acrescentar outras?

No arquivo `numbers.hurtip`:

```hurtip
function doubleValue(value) {
    return value * 2
}

function tripleValue(value) {
    return value * 3
}

function square(value) {
    return value * value
}
```

Agora podemos utilizar essas funções no arquivo `main.hurtip`:

```hurtip
load "numbers.hurtip" as numbers

view(numbers.doubleValue(5))
view(numbers.tripleValue(5))
view(numbers.square(5))
```

Resultado:

```text
10
15
25
```

Sempre que precisarmos dessas operações, podemos carregar nosso módulo.

Que outras funções poderíamos acrescentar?

<!-- discovery:intro-first-library-01 -->

## Outras pessoas conseguem entender nosso código?

Compare estas duas funções:

```hurtip
function x(a) {
    return a * a
}
```

```hurtip
function square(value) {
    return value * value
}
```

As duas fazem a mesma coisa.

Mas qual delas ajuda você a entender o que está acontecendo?

Utilizamos `square`, que significa quadrado em inglês, para indicar o propósito
da função.

Escolher nomes claros facilita a vida de quem vai utilizar, investigar ou
modificar nosso código.

Inclusive a nossa, quando voltarmos ao projeto algum tempo depois.

## Devolvendo resultados

Lembra da instrução `return`?

Imagine que estamos criando uma função para calcular o total de uma compra.

Poderíamos escrever:

```hurtip
function calculateTotal(price, quantity) {
    view(price * quantity)
}
```

Essa função apresenta o resultado no terminal.

Mas e se outro programa precisar utilizar esse resultado para calcular um
desconto?

Podemos utilizar `return`:

```hurtip
function calculateTotal(price, quantity) {
    return price * quantity
}

create total = calculateTotal(20, 3)

view("Total:", total)
view("Desconto:", total * 0.10)
```

Resultado:

```text
Total: 60
Desconto: 6
```

Agora podemos guardar o resultado, utilizá-lo em outros cálculos ou apresentá-lo
quando precisarmos.

Ao criar uma biblioteca, pense também em como outras pessoas poderão utilizar
suas funções.

## A Hurtip já possui bibliotecas?

Sim!

Além dos módulos que podemos criar, a Hurtip possui bibliotecas nativas.

Experimente:

```hurtip
import "math" as math

view(math.sum(10, 5))
```

Resultado:

```text
15
```

Percebeu alguma diferença?

Utilizamos `import` em vez de `load`.

| Instrução | Quando utilizar?                             |
| --------- | -------------------------------------------- |
| `load`    | Para carregar arquivos escritos em Hurtip.   |
| `import`  | Para utilizar bibliotecas nativas da Hurtip. |

As bibliotecas nativas são implementadas no interpretador da linguagem.

Mas você não precisa conhecer C++ ou modificar o interpretador para começar a
criar suas bibliotecas.

Podemos utilizar a própria Hurtip.

[Conheça o sistema de módulos e bibliotecas](../modules.md).

## Será que nossa biblioteca funciona?

Como já vimos, testar apenas uma situação não garante que tudo esteja
funcionando.

Vamos testar nossa função `square()`.

Crie um arquivo chamado `tests.hurtip` dentro da pasta `my-library`.

```hurtip
load "numbers.hurtip" as numbers

view(numbers.square(5))
view(numbers.square(0))
view(numbers.square(-3))
view(numbers.square(2.5))
```

Antes de executar, tente descobrir os resultados.

| Valor | Resultado esperado |
| ----- | -----------------: |
| 5     |                 25 |
| 0     |                  0 |
| -3    |                  9 |
| 2.5   |               6.25 |

Compare os resultados apresentados com aqueles que esperávamos.

## Podemos automatizar nossos testes?

Imagine que nossa biblioteca possui várias funções.

Comparar manualmente todos os resultados pode começar a dar bastante trabalho.

Mas já conhecemos instruções que podem nos ajudar.

Substitua o conteúdo de `tests.hurtip` por:

```hurtip
load "numbers.hurtip" as numbers

function check(description, result, expected) {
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

No Windows:

```powershell
.\hurtip.exe my-library/tests.hurtip
```

No Linux:

```bash
./hurtip my-library/tests.hurtip
```

Resultado esperado:

```text
PASS: Número positivo
PASS: Zero
PASS: Número negativo
PASS: Número decimal
```

Utilizamos uma função para comparar o resultado recebido com o esperado.

- `PASS`: o teste passou.
- `FAIL`: o teste falhou.

Acabamos de criar uma maneira simples de automatizar nossos testes.

Experimente modificar temporariamente a função `square()` e execute os testes
novamente.

O que aconteceu?

Depois, restaure a função original.

## Como outras pessoas vão utilizar nossa biblioteca?

Imagine que alguém recebeu os arquivos que acabamos de criar.

Como essa pessoa descobrirá o que nossa biblioteca faz?

Podemos criar um arquivo chamado `README.md`.

Nossa pasta ficará assim:

```text
my-library/
├── README.md
├── numbers.hurtip
├── main.hurtip
└── tests.hurtip
```

O README pode apresentar:

- O propósito da biblioteca.
- As funções disponíveis.
- Exemplos de utilização.
- Como executar os testes.
- Limitações conhecidas.

Não precisa escrever uma documentação enorme.

Imagine que você está explicando sua biblioteca para alguém que acabou de
conhecê-la.

## Vamos escrever nosso primeiro README?

Abra o arquivo `README.md` e experimente escrever:

```markdown
# Numbers

Uma pequena biblioteca de operações matemáticas desenvolvida em Hurtip.

## Funções disponíveis

- doubleValue(): calcula o dobro de um número.
- tripleValue(): calcula o triplo de um número.
- square(): calcula o quadrado de um número.

## Exemplo de utilização

Carregue o arquivo numbers.hurtip utilizando load.

Utilize numbers.square(5) para calcular o quadrado de 5.

Resultado esperado: 25.
```

A documentação pode crescer junto com a biblioteca.

Sempre que acrescentar uma função ou modificar seu comportamento, lembre-se de
atualizar as informações.

## E se criarmos algo diferente?

Nossa biblioteca de números é apenas um exemplo.

Podemos explorar outras possibilidades:

| Biblioteca           | O que poderia oferecer?                              |
| -------------------- | ---------------------------------------------------- |
| Conversão de medidas | Converter diferentes unidades.                       |
| Jogos                | Calcular pontos e verificar respostas.               |
| Geometria            | Calcular áreas e perímetros.                         |
| Finanças             | Calcular descontos e valores.                        |
| Eletrônica           | Realizar cálculos de tensão, corrente e resistência. |
| Textos               | Organizar e manipular informações.                   |

Você também pode recuperar alguma função que desenvolveu nos capítulos
anteriores.

Talvez ela seja útil em outros projetos.

## Explore possibilidades com a IA

Experimente enviar a seguinte instrução:

> Estou aprendendo a desenvolver bibliotecas em Hurtip. Ajude-me a identificar
> pequenas funções que poderiam ser úteis em diferentes projetos.
>
> Considere os recursos disponíveis na documentação oficial da linguagem.
>
> Caso identifique alguma limitação, explique o que ainda precisamos investigar
> ou desenvolver.
>
> Quero implementar, compreender e testar uma função de cada vez.

Talvez você descubra uma oportunidade de criar algo que ainda não existe na
Hurtip.

## Agora a biblioteca é sua

Escolha o que gostaria de fazer:

- [ ] Acrescentar novas funções à biblioteca.
- [ ] Criar uma biblioteca sobre um assunto do seu interesse.
- [ ] Reutilizar funções de um projeto anterior.
- [ ] Criar novos testes.
- [ ] Melhorar a documentação.
- [ ] Investigar algum recurso que ainda não existe.

Comece com uma pequena ideia.

Desenvolva, teste e documente aquilo que criou.

## Que tal compartilhar?

Uma função que resolveu um problema para você também pode ajudar outras pessoas.

Sua biblioteca não precisa estar completa para que você comece a compartilhar
suas descobertas.

Na próxima etapa, vamos descobrir como publicar nossos projetos e permitir que
outras pessoas conheçam, utilizem e colaborem com aquilo que criamos.

---

[Anterior: E quando o código não funciona?](04-debugging.md) |
[Próximo: Mostre ao mundo o que você criou](06-publishing.md)
