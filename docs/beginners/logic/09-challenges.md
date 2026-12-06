# Desafios de raciocínio lógico

Até aqui, aprendemos a compreender problemas, organizar instruções, combinar
condições, identificar repetições, criar funções e investigar erros.

Agora vamos utilizar esses conhecimentos para explorar novos desafios.

Não existe a obrigação de resolver todos imediatamente. Escolha um que desperte
sua curiosidade e comece experimentando.

## Como abordar um desafio?

Antes de escrever código, experimente responder:

1. Qual problema precisamos resolver?
2. Quais informações temos disponíveis?
3. Quais decisões precisamos tomar?
4. Existem instruções que precisam ser repetidas?
5. Podemos dividir o problema em partes menores?
6. Quais situações poderiam produzir resultados inesperados?

Você pode começar escrevendo suas ideias em português, utilizando pseudocódigo
ou desenhando um diagrama.

Depois, experimente representar sua solução utilizando a Hurtip.

## Desafio 01 — Encontrando um livro

**Conceitos:** condições, repetições e eficiência.

Imagine uma estante com cem livros.

Você precisa encontrar um livro específico, mas não sabe onde ele está.

Organize uma sequência de instruções para realizar essa busca.

Considere algumas possibilidades:

- O livro está na primeira posição.
- O livro está na última posição.
- O livro não está na estante.
- Existem dois exemplares do mesmo livro.

Precisamos continuar procurando depois de encontrar o livro?

E se os livros estiverem organizados em ordem alfabética? Poderíamos desenvolver
uma estratégia diferente?

## Desafio 02 — Controlando um orçamento

**Conceitos:** variáveis, operações matemáticas e decisões.

Você recebeu R$ 100,00 para realizar uma compra.

Os produtos disponíveis são:

| Produto | Preço    |
| ------- | -------- |
| Arroz   | R$ 25,00 |
| Feijão  | R$ 9,00  |
| Leite   | R$ 6,00  |
| Suco    | R$ 8,00  |
| Queijo  | R$ 15,00 |

Desenvolva um programa que calcule o valor total da compra, verifique se o
orçamento é suficiente e informe quanto dinheiro restou.

Para começar, podemos representar algumas informações:

```hurtip
create orcamento = 100
create precoArroz = 25
create precoFeijao = 9
create precoLeite = 6
```

Agora organize o restante das instruções.

O que deveria acontecer se a compra ultrapassasse o orçamento? E se o valor
total fosse exatamente R$ 100,00?

## Desafio 03 — Ensinando um robô a preparar um suco

**Conceitos:** algoritmos, decomposição e condições.

Imagine que você precisa ensinar um robô a preparar um suco de laranja.

O robô não conhece receitas e executa apenas as instruções que recebe.

Descreva as etapas necessárias para realizar essa tarefa.

Depois, considere:

- Não existem laranjas suficientes.
- Uma das laranjas está estragada.
- O recipiente está cheio.
- O equipamento não está funcionando.

Quais instruções poderiam ser reutilizadas? Quais decisões o robô precisaria
tomar?

Experimente dividir o problema em pequenas responsabilidades.

## Desafio 04 — Protegendo uma conta

**Conceitos:** operadores lógicos, repetições e segurança.

Imagine um sistema que permite acessar uma conta utilizando um nome de usuário e
uma senha.

O acesso deve ser permitido somente quando as informações estiverem corretas e a
conta não estiver bloqueada.

Além disso, após três tentativas consecutivas incorretas, a conta deverá ser
bloqueada.

Podemos começar simulando algumas informações:

```hurtip
create usuarioCorreto = true
create senhaCorreta = false
create contaBloqueada = false
create tentativas = 0
create limiteTentativas = 3
```

Como você organizaria as condições e controlaria as tentativas?

Investigue o que deveria acontecer quando uma pessoa acertasse a senha na
terceira tentativa ou tentasse acessar uma conta já bloqueada.

Estamos simulando regras de acesso com informações fictícias. Um sistema real
exigiria outros mecanismos de segurança.

## Desafio 05 — Organizando arquivos

**Conceitos:** funções, decomposição, condições e tratamento de situações
inesperadas.

Vamos recuperar nosso organizador de arquivos.

Imagine que precisamos classificar os seguintes arquivos:

| Arquivo         | Categoria esperada |
| --------------- | ------------------ |
| `foto.png`      | Imagens            |
| `relatorio.pdf` | Documentos         |
| `musica.mp3`    | Áudios             |
| `gravacao.mp4`  | Vídeos             |
| `arquivo.xyz`   | Outros             |

Desenvolva uma função responsável por identificar a categoria de cada arquivo a
partir de sua extensão.

Depois, investigue como seu programa poderia lidar com arquivos sem extensão,
extensões desconhecidas e nomes duplicados.

Não precisamos movimentar arquivos reais neste momento. Nosso objetivo é
desenvolver e testar a lógica da organização.

## Desafio 06 — Crie seu próprio problema

Existe alguma tarefa que você realiza frequentemente e gostaria de automatizar?

Pode ser algo relacionado a jogos, eletrônica, estudos, organização pessoal ou
qualquer outra área que desperte sua curiosidade.

Experimente definir:

- O problema que deseja resolver.
- As informações necessárias.
- As decisões que o programa deverá tomar.
- As instruções que poderão ser reutilizadas.
- As situações que poderão produzir erros.

Comece com uma versão simples.

Conforme sua compreensão evoluir, experimente acrescentar novas funcionalidades.

## Como saber se minha solução funciona?

Executar um programa uma única vez não garante que ele esteja correto.

Experimente registrar seus testes:

| Situação            | Resultado esperado | Resultado obtido |
| ------------------- | ------------------ | ---------------- |
| Situação comum      |                    |                  |
| Valor no limite     |                    |                  |
| Informação inválida |                    |                  |
| Situação inesperada |                    |                  |

Preencha essa tabela de acordo com o desafio escolhido.

Se encontrar uma diferença entre o resultado esperado e o obtido, investigue
suas instruções.

Você também pode comparar sua solução com a de outras pessoas. Diferentes
maneiras de resolver um problema podem revelar novas possibilidades.

## Explore com a inteligência artificial

Apresente sua solução para uma inteligência artificial:

> Estou aprendendo lógica de programação. Analise minha solução, identifique
> situações que não considerei e proponha testes. Não entregue uma solução
> pronta. Quero investigar meus próprios erros e melhorar meu raciocínio.

Se quiser continuar praticando:

> Apresente desafios progressivos de lógica de programação relacionados aos meus
> interesses. Apresente um desafio por vez, aguarde minha resposta e avalie meu
> raciocínio. Utilize a documentação da Hurtip como referência quando apresentar
> exemplos em código.

Você também pode pedir que a inteligência artificial compare diferentes
estratégias para resolver um mesmo problema.

Consulte a [referência da linguagem Hurtip](../../language-reference.md) sempre
que precisar.

## Compartilhe o que você descobriu

Você não precisa guardar suas experiências apenas para si.

Compartilhe suas soluções, dúvidas, descobertas e dificuldades com a comunidade.

Talvez outra pessoa tenha encontrado uma maneira diferente de resolver o mesmo
problema. Talvez sua solução ajude alguém que está começando.

Aprender também é construir conhecimento coletivamente.

## Antes de continuar

Não precisamos memorizar todas as instruções de uma linguagem para desenvolver
nosso raciocínio.

O importante é compreender os problemas, investigar possibilidades, organizar
nossas ideias e experimentar soluções.

No próximo capítulo, vamos reunir esses conhecimentos para desenvolver um
programa completo utilizando a Hurtip.

---

[Anterior: Investigando erros e possibilidades](08-logical-errors.md) |
[Voltar ao módulo](README.md) |
[Próximo: Do raciocínio ao código](10-from-logic-to-code.md)
