# Entrada, processamento e saída

Imagine que você está no mercado e deseja saber quanto vai gastar antes de
chegar ao caixa.

Você encontrou três produtos:

| Produto         | Preço    |
| --------------- | -------- |
| Suco de laranja | R$ 8,00  |
| Pão             | R$ 6,00  |
| Queijo          | R$ 12,00 |

Para descobrir o valor total da compra, precisamos conhecer os preços, realizar
um cálculo e apresentar o resultado.

Essas três etapas estão presentes em muitos programas: entrada, processamento e
saída (_input, processing and output_).

## De onde vêm as informações?

Imagine que você decidiu comprar dois sucos de laranja.

Agora precisamos conhecer não apenas os preços, mas também as quantidades.

Podemos organizar nosso raciocínio:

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

Na Hurtip, podemos representar esse processo utilizando variáveis:

```hurtip
// Informações dos produtos
create precoSuco = 8
create quantidadeSuco = 2
create precoPao = 6
create precoQueijo = 12

// Processamento
create total = (precoSuco * quantidadeSuco) + precoPao + precoQueijo

// Saída
view("Total da compra: R$", total)
```

Resultado esperado:

```text
Total da compra: R$ 34
```

Utilizamos `create` para armazenar informações, realizamos operações matemáticas
e utilizamos `view()` para apresentar o resultado.

Experimente alterar os preços e a quantidade de sucos. Antes de executar, tente
calcular mentalmente o resultado.

<!-- discovery:logic-input-process-output-01 -->

## Realizando operações matemáticas

Na Hurtip, podemos utilizar diferentes operadores para realizar cálculos:

| Operador | Operação      | Exemplo |
| -------- | ------------- | ------- |
| `+`      | Adição        | `8 + 2` |
| `-`      | Subtração     | `8 - 2` |
| `*`      | Multiplicação | `8 * 2` |
| `/`      | Divisão       | `8 / 2` |

Podemos utilizar parênteses para organizar nossos cálculos e indicar quais
operações devem ser realizadas primeiro.

Experimente comparar:

```hurtip
view(2 + 3 * 4)
view((2 + 3) * 4)
```

Por que os resultados são diferentes?

## Recebendo informações do usuário

Até agora, definimos as informações diretamente no código.

Mas imagine que queremos permitir que uma pessoa forneça suas próprias
informações durante a execução do programa.

Na Hurtip, podemos utilizar `read()`:

```hurtip
// Receber uma informação
create nome = read("Digite seu nome: ")

// Apresentar o resultado
view("Olá,", nome)
```

Agora o resultado depende da informação fornecida pelo usuário.

Também podemos utilizar `write()` para apresentar informações sem adicionar
automaticamente uma quebra de linha.

```hurtip
write("Digite seu nome: ")
create nome = read()

view("Bem-vindo,", nome)
```

| Função    | Responsabilidade                                       |
| --------- | ------------------------------------------------------ |
| `read()`  | Receber informações pelo terminal.                     |
| `view()`  | Apresentar informações com quebra de linha.            |
| `write()` | Apresentar informações sem quebra de linha automática. |

A quebra de linha funciona como apertar Enter ao escrever um texto. Com
`view()`, o próximo texto aparece em uma nova linha. Com `write()`, ele aparece
na mesma linha.

Exemplo com `view()`:

```hurtip
view("Olá")
view("Mundo")
```

Resultado:

```text
Olá
Mundo
```

Exemplo com `write()`:

```hurtip
write("Olá")
write("Mundo")
```

Resultado:

```text
OláMundo
```

Se quiser separar as palavras na mesma linha, basta adicionar um espaço depois
de `Olá`, dentro das aspas:

```hurtip
write("Olá ")
write("Mundo")
```

Resultado:

```text
Olá Mundo
```

## Todas as informações são iguais?

Observe estas duas variáveis:

```hurtip
create preco = 8
create produto = "Suco de laranja"
```

A primeira armazena um número. A segunda armazena um texto.

Chamamos essas diferentes representações de tipos de dados (_data types_).

| Tipo    | Significado  | Exemplo           |
| ------- | ------------ | ----------------- |
| Number  | Número       | `25`              |
| String  | Texto        | `"Suco"`          |
| Boolean | Valor lógico | `true` ou `false` |

Na Hurtip, a função `read()` retorna um texto, mesmo quando digitamos números.

Para utilizar esse texto em cálculos, precisamos convertê-lo em um valor
numérico.

Podemos utilizar a biblioteca `string`:

```hurtip
import "string"

create entrada = read("Digite o preco: ")
create preco = string.toNumber(entrada)

view("Preco de duas unidades:", preco * 2)
```

Não precisamos conhecer todas as funcionalidades das bibliotecas agora. Basta
compreender que podemos utilizar recursos existentes para realizar determinadas
tarefas.

Esse exemplo espera que o usuário informe um número válido.

## Como outras linguagens recebem informações?

Cada linguagem possui sua própria sintaxe e seus recursos para entrada e saída.

| Linguagem              | Entrada    | Saída           |
| ---------------------- | ---------- | --------------- |
| Python                 | `input()`  | `print()`       |
| JavaScript (navegador) | `prompt()` | `console.log()` |
| C++                    | `std::cin` | `std::cout`     |
| Hurtip                 | `read()`   | `view()`        |

Esses recursos possuem particularidades, mas podemos utilizá-los para
representar ideias semelhantes.

Utilizar nomes de variáveis em inglês é uma convenção amplamente adotada.
Durante nosso aprendizado, utilizaremos nomes e comentários em português para
facilitar a compreensão.

## Toda entrada vem de um teclado?

Imagine uma lâmpada que acende automaticamente quando o ambiente fica escuro.

Podemos utilizar um sensor para identificar a luminosidade do ambiente.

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

Nesse exemplo, nossa entrada vem de um componente eletrônico e nossa saída é uma
ação no mundo físico.

| Possíveis entradas | Possíveis saídas               |
| ------------------ | ------------------------------ |
| Teclado            | Mensagem na tela               |
| Sensor             | Componente eletrônico acionado |
| Câmera             | Imagem processada              |
| Arquivo            | Novo arquivo                   |
| Outro programa     | Informação enviada             |

A programação não está limitada ao que acontece dentro de uma tela.

## E se recebermos uma informação incorreta?

Vamos voltar ao mercado.

Imagine que alguém informou uma quantidade negativa de sucos.

```hurtip
create preco = 8
create quantidade = -2

view(preco * quantidade)
```

Resultado:

```text
-16
```

Matematicamente, o resultado está correto.

Mas faz sentido comprar uma quantidade negativa de produtos?

Precisamos verificar se as informações recebidas são adequadas antes de
utilizá-las.

Chamamos esse processo de validação (_validation_).

No próximo capítulo, vamos conhecer instruções que nos permitem tomar decisões
com base nessas informações.

## Experimente

### Desafio 01 — Quanto ainda posso gastar?

Imagine que você possui R$ 50,00 para realizar uma compra.

Desenvolva um programa que calcule o valor total dos produtos e informe quanto
dinheiro restou.

Você pode começar utilizando:

```hurtip
create orcamento = 50
create preco = 8
create quantidade = 3
```

Identifique a entrada, o processamento e a saída.

O que aconteceria se a compra ultrapassasse o orçamento?

### Desafio 02 — Um ventilador inteligente

Imagine que você deseja criar um ventilador que funciona automaticamente de
acordo com a temperatura do ambiente.

Pense sobre:

- De onde viria a informação sobre a temperatura?
- Como o sistema decidiria quando ligar o ventilador?
- O que aconteceria quando a temperatura diminuísse?
- E se o sensor deixasse de funcionar?

Organize suas instruções em português ou pseudocódigo.

Não precisamos conhecer eletrônica para começar a pensar sobre o funcionamento
desse sistema.

## Explore com a inteligência artificial

Apresente sua solução para uma inteligência artificial:

> Estou aprendendo sobre entrada, processamento e saída. Analise minhas
> instruções, identifique informações necessárias e possíveis valores inválidos.
> Ajude-me a melhorar meu raciocínio sem entregar uma solução pronta.

Se quiser continuar praticando:

> Apresente desafios envolvendo entrada, processamento e saída relacionados aos
> meus interesses. Apresente um desafio por vez, aguarde minha resposta e
> aumente a dificuldade conforme eu evoluir. Utilize a documentação da Hurtip
> como referência para os exemplos em código.

Consulte a [referência da linguagem Hurtip](../../language-reference.md) sempre
que precisar.

## Antes de continuar

Aprendemos que um programa pode receber informações, executar instruções e
produzir resultados.

| Etapa                        | Responsabilidade                                  |
| ---------------------------- | ------------------------------------------------- |
| Entrada (_input_)            | Receber informações.                              |
| Processamento (_processing_) | Executar instruções utilizando essas informações. |
| Saída (_output_)             | Apresentar ou produzir um resultado.              |

Mas nem sempre queremos executar as mesmas instruções para todas as informações
recebidas.

Lembra da história do mercado?

Dependendo dos produtos disponíveis, precisaríamos tomar decisões diferentes.

No próximo capítulo, vamos descobrir como representar essas decisões dentro de
um programa.

---

[Anterior: O que é um algoritmo?](02-algorithms.md) |
[Voltar ao módulo](README.md) | [Próximo: Tomando decisões](04-decisions.md)
