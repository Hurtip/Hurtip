# Construa com a gente

Talvez você tenha chegado até aqui sem saber escrever uma linha de código.

Talvez já programasse antes de conhecer a Hurtip.

Não importa de onde você veio.

Existem coisas que ainda não descobrimos, problemas que ainda não resolvemos e
ideias que ainda não exploramos.

Você pode fazer parte disso.

## Nosso código está aberto

Já teve curiosidade de descobrir como um programa funciona por dentro?

Em projetos open source, você pode estudar, utilizar, modificar e compartilhar o
código, respeitando a licença do projeto.

A Hurtip nasceu nesse universo.

Você pode explorar nosso código, criar suas próprias versões, propor mudanças e
experimentar coisas que talvez nem tenhamos imaginado.

## O que você sabe pode ajudar alguém

Imagine que estamos criando uma biblioteca de eletrônica.

Uma pessoa que trabalha com eletrônica pode conhecer uma solução que nenhum dos
desenvolvedores considerou.

Mesmo sem saber programar.

Isso também vale para matemática, música, design, mecânica e tantas outras
áreas.

A programação é uma ferramenta. O conhecimento pode vir de qualquer lugar.

Você pode ajudar encontrando problemas, escrevendo exemplos, testando
funcionalidades, compartilhando ideias, criando bibliotecas ou ajudando alguém
que está começando.

Não precisa esperar concluir nenhuma trilha para participar.

## Encontrou algo estranho?

Talvez você esteja experimentando um programa e perceba que alguma coisa não
funciona como esperava.

Ou tenha uma ideia para uma funcionalidade que ainda não existe.

É aí que entram as **Issues**.

Utilizamos esse espaço para compartilhar problemas, propostas e discussões.

Antes de criar uma Issue, veja se alguém já está discutindo algo parecido.

Conte o que estava tentando fazer, o que aconteceu e o que gostaria que fosse
possível.

Não precisa chegar com uma solução pronta.

[Veja o que está sendo discutido na Hurtip](https://github.com/Hurtip/Hurtip/issues).

## E se sua ideia ainda não for possível?

Talvez você queira criar alguma coisa que a linguagem ainda não consegue fazer.

Compartilhe essa ideia.

Podemos investigar juntos quais recursos estão faltando e o que precisamos
desenvolver.

Se quiser trabalhar em uma funcionalidade, converse com quem mantém o projeto
para entender o que já está sendo feito.

Comece pequeno: uma função, um teste, uma biblioteca ou uma melhoria na
documentação.

Problemas grandes também podem ser divididos em pequenas partes.

Lembra da [decomposição de problemas](logic/07-decomposition.md)?

## Quer uma cópia da Hurtip?

Vamos criar um **Fork**.

Um Fork é uma cópia de um repositório associada à sua conta no GitHub.

Você pode experimentar mudanças sem modificar diretamente o projeto original.

1. Entre no [repositório da Hurtip](https://github.com/Hurtip/Hurtip).
2. Procure o botão `Fork`.
3. Clique em `Create fork`.

Agora você tem sua própria cópia.

Para trazer essa cópia para seu computador:

```bash
git clone https://github.com/SEU-USUARIO/Hurtip.git Hurtip-contribution

cd Hurtip-contribution
```

Substitua `SEU-USUARIO` pelo seu nome no GitHub.

Se a pasta já existir, escolha outro nome.

## Abra seu próprio caminho

Vamos criar uma branch.

Uma branch permite trabalhar em mudanças separadamente da linha principal do
projeto.

```bash
git switch -c docs/improve-example
```

Nesse exemplo, vamos melhorar alguma coisa na documentação.

Você pode escolher outro nome de acordo com aquilo que pretende desenvolver.

Agora explore os arquivos e faça sua alteração.

## O que mudou?

Antes de compartilhar, confira o que você fez:

```bash
git status

git diff
```

Selecione apenas os arquivos relacionados à sua contribuição.

Por exemplo:

```bash
git add docs/beginners/02-first-program.md
```

Ou, se estiver trabalhando na trilha de lógica:

```bash
git add docs/beginners/logic/01-problem-solving.md
```

Confira novamente:

```bash
git diff --staged

git diff --staged --check
```

Registre sua mudança:

```bash
git commit -m "docs: improve beginner programming example"
```

E envie para seu Fork:

```bash
git push -u origin docs/improve-example
```

## Criou alguma coisa? Compartilhe.

Suas mudanças estão no seu Fork.

Mas como fazer com que elas também façam parte da Hurtip?

É aí que entra o **Pull Request**, ou simplesmente PR.

Abra seu Fork no GitHub e crie um Pull Request direcionado ao repositório
original e à branch indicada pelo projeto.

Conte um pouco sobre sua contribuição:

- O que você encontrou?
- O que modificou?
- Por que escolheu essa solução?
- Como verificou se funciona?

Outras pessoas poderão analisar suas mudanças, conversar com você e sugerir
melhorias.

[Explore os Pull Requests da Hurtip](https://github.com/Hurtip/Hurtip/pulls).

Ah, e não confunda: `git pull` busca e integra alterações remotas. Pull Request
é uma proposta de mudança.

## Como tudo isso se conecta?

Um caminho possível seria:

```text
Encontrei algo interessante
            ↓
Compartilhei em uma Issue
            ↓
Criei um Fork
            ↓
Clonei o projeto
            ↓
Criei uma Branch
            ↓
Experimentei uma mudança
            ↓
Registrei um Commit
            ↓
Enviei com Push
            ↓
Abri um Pull Request
            ↓
Revisão da contribuição
```

Não existe uma única maneira de colaborar.

Nem toda contribuição precisa de todos esses passos.

Uma pequena correção também faz parte da construção.

## Alguém sugeriu mudanças no seu código?

Converse.

Explique por que fez daquela maneira, investigue outras possibilidades e
questione aquilo que não entende.

A revisão não é uma competição.

É uma oportunidade de conhecer outras formas de resolver o mesmo problema.

Nem toda contribuição será incorporada ao projeto. Existem decisões técnicas,
prioridades e questões de segurança que precisamos considerar.

Ainda assim, podemos aprender durante o processo.

## Explore com a IA

Encontrou uma Issue interessante, mas não sabe por onde começar?

Experimente perguntar:

> Ajude-me a entender esta Issue e descobrir o que preciso aprender para
> trabalhar nela. Não implemente tudo imediatamente.

Durante o desenvolvimento:

> Que outras soluções existem para esse problema? Quais são as vantagens e
> limitações da minha abordagem?

Antes de abrir um Pull Request:

> Revise minhas alterações e me ajude a identificar situações que ainda preciso
> testar.

Entenda o código que está propondo, teste suas soluções e nunca diga que
realizou testes que não executou.

Não compartilhe senhas, tokens ou informações confidenciais.

A IA pode ajudar você a investigar. As decisões continuam sendo suas.

[Explore outras maneiras de utilizar a IA](using-ai.md).

## Seu trabalho merece reconhecimento

Uma contribuição incorporada ao projeto pode registrar publicamente uma parte da
sua história.

Também estamos construindo uma proposta de certificação gratuita para reconhecer
diferentes experiências de aprendizado e colaboração.

Queremos reconhecer quem cria projetos, desenvolve funcionalidades, melhora
documentações, identifica problemas e compartilha conhecimento.

Os critérios de avaliação e emissão dos certificados ainda serão discutidos com
a comunidade.

Você também pode reunir seus programas, bibliotecas, Issues e Pull Requests em
seu portfólio.

Não precisa esperar ter anos de experiência para mostrar o que está construindo.

## Já sabe programar?

Explore nossos projetos.

Crie uma biblioteca, investigue algum problema, revise contribuições ou ajude
alguém que está escrevendo seu primeiro programa.

Não queremos criar uma distância entre quem está começando e quem já possui
experiência.

Todos podemos ensinar alguma coisa.

Todos podemos aprender alguma coisa.

## Explore o que estamos construindo

- [Organização Hurtip](https://github.com/Hurtip).
- [Código-fonte da linguagem](https://github.com/Hurtip/Hurtip).
- [Hurtip Learning](https://hurtip.github.io/learning/).
- [Vector](https://github.com/Hurtip/vector).
- [Path](https://github.com/Hurtip/path).
- [Issues](https://github.com/Hurtip/Hurtip/issues).
- [Pull Requests](https://github.com/Hurtip/Hurtip/pulls).

Antes de contribuir diretamente com os projetos, conheça também nossos acordos
de convivência e colaboração:

- [Guia de contribuição](../../CONTRIBUTING.md).
- [Código de conduta](../../CODE_OF_CONDUCT.md).
- [Governança](../../GOVERNANCE.md).
- [Progressão de responsabilidades](../governance/ROLE-PROGRESSION.md).
- [Política de revisão](../governance/REVIEW-POLICY.md).

## E agora?

Continue criando.

Explore a [lógica de programação](logic/README.md), invente seus próprios
desafios ou comece aquele projeto que estava pensando em desenvolver.

Entregamos o conhecimento, o material, a comunidade e a liberdade para criar.

Não cobramos por isso.

Nossa recompensa é o comprometimento de quem decide aprender, compartilhar
conhecimento e construir com a gente.

O conhecimento é livre. O caminho é seu. A construção é coletiva.

**A Hurtip é do povo. De pessoas, para pessoas.**

---

**Explore. Questione. Experimente. Construa. Compartilhe.**

[Voltar ao guia](README.md) ·
[Explore a Hurtip no GitHub](https://github.com/Hurtip)
