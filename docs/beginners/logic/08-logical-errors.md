# Investigando erros e possibilidades

Lembra do nosso organizador de arquivos?

Imagine que o programa encontrou dois arquivos com o mesmo nome e precisa
colocá-los na mesma pasta.

O que deveria acontecer?

- Substituir o arquivo existente?
- Alterar o nome do novo arquivo?
- Ignorar o arquivo?
- Perguntar ao usuário?

Talvez nosso programa esteja funcionando exatamente como planejamos, mas ainda
não esteja preparado para essa situação.

Programar também envolve investigar possibilidades que não consideramos
inicialmente.

## Quando o código funciona, mas o resultado está errado

Imagine que precisamos calcular o preço total de uma compra.

```hurtip
create preco = 8
create quantidade = 3

// Calcular o total
create total = preco + quantidade

view(total)
```

O programa apresenta o resultado `11`.

Mas esperávamos `24`.

O computador executou corretamente nossas instruções. O problema está na maneira
como organizamos o cálculo.

Deveríamos utilizar multiplicação em vez de adição.

Chamamos isso de erro de lógica (_logic error_).

## Nem todos os erros são iguais

Durante o desenvolvimento, podemos encontrar diferentes tipos de erros.

| Tipo                               | Característica                                             |
| ---------------------------------- | ---------------------------------------------------------- |
| Erro de sintaxe (_syntax error_)   | Uma instrução foi escrita incorretamente.                  |
| Erro de execução (_runtime error_) | Um problema ocorreu durante a execução.                    |
| Erro de lógica (_logic error_)     | O programa executou, mas produziu um resultado indesejado. |

Esses conceitos existem em diferentes linguagens de programação, embora as
mensagens de erro e os mecanismos de diagnóstico possam variar.

Nem sempre o computador consegue identificar que nosso raciocínio está
incorreto.

Por isso, precisamos testar nossas soluções.

## Investigando situações inesperadas

Vamos recuperar nosso sistema de segurança.

Imagine que uma pessoa precisa apresentar um cartão autorizado e informar a
senha correta.

```hurtip
create cartaoAutorizado = true
create senhaCorreta = false

// Verificar as condições de acesso
if (cartaoAutorizado or senhaCorreta) {
    view("Acesso permitido")
} else {
    view("Acesso negado")
}
```

O programa permitirá a entrada mesmo com a senha incorreta.

Consegue identificar o problema?

Antes de modificar o código, investigue as possíveis combinações de valores.

Lembra dos operadores lógicos?

Uma pequena alteração pode mudar completamente o comportamento de um programa.

Estamos simulando uma regra de acesso, não implementando um sistema de segurança
completo.

## Testando os limites

Imagine que uma compra não pode ultrapassar R$ 50,00.

```hurtip
create total = 50
create orcamento = 50

if (total < orcamento) {
    view("Compra permitida")
} else {
    view("Compra negada")
}
```

O programa negará uma compra de exatamente R$ 50,00.

Mas essa compra realmente ultrapassa o orçamento?

Podemos investigar diferentes valores:

| Total    | Resultado esperado |
| -------- | ------------------ |
| R$ 49,00 | Compra permitida   |
| R$ 50,00 | Compra permitida   |
| R$ 51,00 | Compra negada      |

Experimente executar o programa com esses valores e comparar os resultados.

Testar valores próximos aos limites nos ajuda a identificar situações que
poderiam passar despercebidas.

## E quando não sabemos o que fazer?

Vamos voltar ao organizador de arquivos.

Imagine que o programa encontrou um arquivo com o mesmo nome de outro que já
existe.

Podemos simular essa situação:

```hurtip
create arquivoExistente = true

if (arquivoExistente) {
    view("Conflito encontrado. Operação interrompida.")
} else {
    view("Arquivo pode ser movido")
}
```

Em vez de substituir automaticamente o arquivo, decidimos interromper a
operação.

Isso nos permite investigar o problema sem correr o risco de perder informações.

Esse exemplo apenas simula uma decisão. Nenhum arquivo real está sendo
movimentado.

Dependendo da situação, interromper uma operação pode ser mais adequado do que
continuar sem saber quais serão suas consequências.

## Como investigar um erro?

Quando encontrar um comportamento inesperado, experimente seguir algumas etapas:

1. Identifique o resultado esperado.
2. Observe o resultado apresentado.
3. Investigue quais instruções produziram esse resultado.
4. Altere uma coisa de cada vez.
5. Execute novamente e compare os resultados.

Podemos utilizar `view()` para acompanhar os valores das variáveis durante a
execução.

```hurtip
create preco = 8
create quantidade = 3

view("Preço:", preco)
view("Quantidade:", quantidade)

create total = preco * quantidade

view("Total:", total)
```

Essa prática pode ajudar durante a depuração (_debugging_), processo de
investigação e correção de problemas em um programa.

Não precisamos modificar todo o código para investigar um erro.

## Experimente

### Desafio 01 — Organizando arquivos com segurança

Imagine que seu organizador encontrou as seguintes situações:

- Dois arquivos possuem o mesmo nome.
- Um arquivo não possui extensão.
- Não existe uma pasta adequada para determinado arquivo.
- Um arquivo não pode ser movimentado.

Como seu programa deveria lidar com cada situação?

Organize suas decisões antes de escrever o código.

### Desafio 02 — Investigando uma repetição

Observe o programa:

```hurtip
create contador = 1

while (contador < 5) {
    view(contador)
    ++contador
}
```

Imagine que nosso objetivo é apresentar os números de 1 até 5.

O programa atende ao nosso objetivo?

Identifique o problema, modifique a condição e compare os resultados.

## Explore com a inteligência artificial

Apresente seu código para uma inteligência artificial:

> Estou aprendendo a identificar erros de lógica. Analise meu programa,
> apresente situações em que ele pode produzir resultados inesperados e me ajude
> a investigar o problema sem entregar a correção imediatamente.

Se quiser continuar praticando:

> Apresente pequenos programas em Hurtip contendo erros de lógica. Utilize a
> documentação da linguagem como referência. Apresente um desafio por vez,
> aguarde minha resposta e aumente a dificuldade conforme eu evoluir.

Consulte a [referência da linguagem Hurtip](../../language-reference.md) sempre
que precisar.

## Antes de continuar

Aprendemos que desenvolver um programa não significa apenas escrever instruções
que funcionam.

Também precisamos questionar nossas decisões, testar diferentes possibilidades e
considerar as consequências de nossas instruções.

Nem sempre existe apenas uma solução para um problema.

Podemos comparar alternativas, identificar suas vantagens e escolher aquela que
melhor atende ao nosso objetivo.

No próximo capítulo, vamos reunir os conhecimentos que desenvolvemos até aqui e
explorar novos desafios de raciocínio lógico.

---

[Anterior: Dividindo problemas em partes menores](07-decomposition.md) |
[Voltar ao módulo](README.md) |
[Próximo: Desafios de raciocínio lógico](09-challenges.md)
