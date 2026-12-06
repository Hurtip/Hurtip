# Dividindo problemas em partes menores

Imagine que sua pasta de Downloads possui centenas de arquivos desorganizados.

Existem imagens, documentos, vídeos e músicas misturados.

Você decide desenvolver um programa para organizar esses arquivos
automaticamente.

Por onde começaria?

Quando observamos um problema inteiro, ele pode parecer complicado. Mas podemos
facilitar nossa tarefa dividindo o problema em partes menores.

Chamamos esse processo de decomposição (_decomposition_).

## Dividindo nosso problema

Antes de escrever código, podemos identificar as principais tarefas do nosso
organizador:

1. Identificar os arquivos existentes.
2. Descobrir o tipo de cada arquivo.
3. Verificar se existe uma pasta adequada.
4. Mover os arquivos.
5. Informar o resultado da organização.

Agora podemos investigar cada tarefa separadamente.

Não precisamos resolver todos os problemas ao mesmo tempo.

Podemos começar identificando os tipos de arquivos e, quando essa parte estiver
funcionando, avançar para a próxima.

## Reutilizando instruções — FUNCTION

Lembra da nossa história do mercado?

Imagine que precisamos calcular o preço total de diferentes produtos.

Em vez de escrever o mesmo cálculo diversas vezes, podemos criar uma função
(_function_).

Na Hurtip, utilizamos `function`:

```hurtip
// Calcular o preço total de um produto
function calcularTotal(preco, quantidade) {
    return preco * quantidade
}

view(calcularTotal(8, 2))
view(calcularTotal(6, 3))
view(calcularTotal(12, 1))
```

Nossa função recebe duas informações, realiza um cálculo e devolve o resultado.

| Elemento              | Significado                         |
| --------------------- | ----------------------------------- |
| `function`            | Declara uma função.                 |
| `calcularTotal`       | Nome da função.                     |
| `preco`, `quantidade` | Parâmetros que recebem informações. |
| `return`              | Devolve o resultado.                |

Podemos utilizar essa mesma função quantas vezes precisarmos, fornecendo valores
diferentes.

Experimente calcular o preço total de outros produtos.

## Como outras linguagens representam funções?

Cada linguagem possui sua própria sintaxe para declarar funções.

| Linguagem  | Início da declaração                                    |
| ---------- | ------------------------------------------------------- |
| Python     | `def calcularTotal(preco, quantidade):`                 |
| JavaScript | `function calcularTotal(preco, quantidade)`             |
| C++        | `double calcularTotal(double preco, double quantidade)` |
| Hurtip     | `function calcularTotal(preco, quantidade)`             |

Esses exemplos representam apenas o início da declaração.

A maneira de escrever muda, mas a ideia de organizar e reutilizar instruções
permanece.

Continuaremos utilizando nomes em português para facilitar o aprendizado, embora
utilizar nomes de funções e variáveis em inglês seja uma convenção amplamente
adotada na programação.

## Voltando ao nosso organizador de arquivos

Podemos começar desenvolvendo uma função responsável por identificar o tipo de
um arquivo pela sua extensão.

```hurtip
// Identificar o tipo pela extensão do arquivo
function identificarTipo(extensao) {
    if (extensao == "png" or extensao == "jpg") {
        return "Imagens"
    }

    if (extensao == "pdf" or extensao == "txt") {
        return "Documentos"
    }

    return "Outros"
}

view(identificarTipo("png"))
view(identificarTipo("pdf"))
view(identificarTipo("mp3"))
```

Perceba que estamos utilizando conhecimentos dos capítulos anteriores:
variáveis, condições e operadores lógicos.

Ainda não estamos movimentando arquivos reais. Estamos desenvolvendo apenas uma
parte da lógica do nosso organizador.

Experimente acrescentar uma condição para identificar arquivos de áudio.

## Cada parte possui uma responsabilidade

Imagine que nosso organizador cresceu.

Podemos representar sua estrutura da seguinte maneira:

```text
Organizador de arquivos
    |
    +-- Identificar arquivos
    +-- Identificar tipos
    +-- Verificar pastas
    +-- Mover arquivos
    +-- Apresentar resultados
```

Separar responsabilidades pode facilitar a compreensão, os testes e a manutenção
do programa.

Se a identificação dos tipos apresentar um erro, podemos começar investigando
essa parte, em vez de revisar todas as instruções.

Mas isso não significa que precisamos dividir absolutamente tudo.

Criar partes desnecessárias também pode dificultar a compreensão.

O objetivo é organizar o problema de maneira que faça sentido.

## Experimente

### Desafio 01 — Organizando arquivos

Amplie nossa função `identificarTipo` para reconhecer:

- Imagens.
- Documentos.
- Músicas.
- Vídeos.
- Arquivos desconhecidos.

Depois, teste diferentes extensões e observe os resultados.

### Desafio 02 — Criando um sistema de compras

Imagine que você deseja desenvolver um programa para controlar as despesas de
uma compra.

O programa precisa receber os preços, calcular o total, verificar o orçamento e
informar quanto dinheiro restou.

Como você dividiria esse problema?

Identifique quais tarefas poderiam ser representadas por funções e quais
informações cada função precisaria receber.

Não se preocupe em desenvolver o programa inteiro imediatamente. Comece
organizando suas ideias.

## Explore com a inteligência artificial

Apresente sua ideia para uma inteligência artificial:

> Estou aprendendo sobre decomposição de problemas. Analise minha proposta e me
> ajude a identificar responsabilidades, instruções reutilizáveis e divisões
> desnecessárias. Não desenvolva o programa inteiro. Quero compreender como
> organizar minha própria solução.

Se quiser continuar praticando:

> Apresente desafios em que eu precise dividir problemas em partes menores e
> desenvolver funções. Apresente um desafio por vez, aguarde minha resposta e
> aumente a dificuldade conforme eu evoluir. Utilize a documentação da Hurtip
> como referência para os exemplos em código.

Consulte a [referência da linguagem Hurtip](../../language-reference.md) sempre
que precisar.

## Antes de continuar

Aprendemos que podemos dividir problemas complexos em partes menores, organizar
responsabilidades e reutilizar instruções.

Uma função pode receber informações, executar instruções e devolver um
resultado.

Mas imagine que nosso organizador encontra dois arquivos com o mesmo nome.

O que deveria acontecer?

Deveríamos substituir um deles? Alterar seu nome? Ignorar o arquivo?

Nem sempre nossa primeira solução considera todas as possibilidades.

No próximo capítulo, vamos investigar erros, comportamentos inesperados e
maneiras de melhorar nossas soluções.

---

[Anterior: Identificando padrões e repetições](06-repetition.md) |
[Voltar ao módulo](README.md) |
[Próximo: Investigando erros e possibilidades](08-logical-errors.md)
