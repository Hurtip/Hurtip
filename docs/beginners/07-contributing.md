# 07 — Você também pode fazer parte disso

Talvez você esteja aprendendo lógica de programação, desenvolvendo seus
primeiros programas ou explorando uma linguagem diferente.

Independentemente de onde começou, você tem algo a acrescentar.

A Hurtip é um projeto open source, experimental e independente. Existem
problemas para resolver, ideias para explorar e possibilidades que ainda não
descobrimos.

Você também pode participar disso.

## Não precisa saber programar para contribuir

Imagine que estamos desenvolvendo uma biblioteca de eletrônica.

Uma pessoa que trabalha nessa área pode conhecer uma solução que ainda não foi
considerada pelos desenvolvedores, mesmo sem saber programar.

Isso também acontece com matemática, música, design, mecânica e diversas outras
áreas.

A programação é uma ferramenta. O conhecimento que utilizamos para resolver
problemas pode vir de qualquer lugar.

Você pode contribuir:

- Compartilhando ideias e conhecimentos.
- Identificando problemas e sugerindo funcionalidades.
- Melhorando documentações e exemplos.
- Testando funcionalidades.
- Desenvolvendo programas e bibliotecas.
- Ajudando outras pessoas a aprender.

O que parece simples para você pode ser uma descoberta importante para outra
pessoa.

## Aprenda enquanto contribui

Durante seu aprendizado, uma solução desenvolvida em um exercício pode dar
origem a uma ferramenta, biblioteca ou funcionalidade.

Você também pode identificar erros nos materiais, sugerir desafios e
compartilhar diferentes maneiras de resolver um problema.

Não precisa concluir as trilhas para começar a colaborar.

- [Introdução à programação](README.md).
- [Lógica de programação](logic/README.md).

## Como compartilhar uma ideia ou problema?

Utilizamos as Issues do GitHub para registrar problemas, propostas e discussões.

Antes de abrir uma Issue, verifique se existe alguma discussão semelhante.

Ao apresentar sua ideia, explique:

- O que estava tentando fazer?
- Qual dificuldade encontrou?
- O que gostaria que fosse possível?
- Por que isso seria útil?

Não precisa apresentar uma solução completa.

[Explore as Issues da Hurtip](https://github.com/Hurtip/Hurtip/issues).

## E se eu quiser desenvolver uma funcionalidade?

Comece com uma pequena responsabilidade: uma função, um teste, uma biblioteca ou
uma melhoria na documentação.

Antes de desenvolver, converse com os responsáveis pelo projeto e procure
compreender:

- Qual problema precisa ser resolvido?
- Alguém já está trabalhando nisso?
- Qual comportamento esperamos?
- Como podemos testar a solução?

Isso evita trabalho duplicado e facilita a colaboração.

Assim como aprendemos na [decomposição de problemas](logic/07-decomposition.md),
podemos dividir um projeto complexo em pequenas responsabilidades.

Se a Hurtip ainda não possui os recursos necessários para sua ideia, compartilhe
essa necessidade. Podemos investigar juntos o que precisa ser desenvolvido.

## Vamos realizar uma contribuição?

### 1. Crie um Fork

Um Fork é uma cópia de um repositório associada à sua conta no GitHub.

Acesse o [repositório da Hurtip](https://github.com/Hurtip/Hurtip), selecione a
opção Fork e crie sua cópia.

Depois, clone o Fork:

```bash
git clone https://github.com/SEU-USUARIO/Hurtip.git Hurtip-contribution

cd Hurtip-contribution
```

Substitua `SEU-USUARIO` pelo seu nome de usuário no GitHub.

Se o diretório já existir, escolha outro nome.

### 2. Crie uma branch

Uma branch permite desenvolver mudanças separadamente da linha principal do
projeto.

```bash
git switch -c docs/improve-example
```

Agora você pode modificar os arquivos relacionados à sua contribuição.

### 3. Revise suas mudanças

```bash
git status
git diff
```

Observe o que foi modificado e selecione os arquivos que deseja registrar.

Por exemplo:

```bash
git add docs/beginners/02-first-program.md
```

Ou, se estiver contribuindo com a trilha de lógica:

```bash
git add docs/beginners/logic/01-problem-solving.md
```

Selecione apenas os arquivos que realmente modificou.

Revise o conteúdo selecionado:

```bash
git diff --staged
git diff --staged --check
```

### 4. Registre e envie sua contribuição

```bash
git commit -m "docs: improve beginner programming example"

git push -u origin docs/improve-example
```

A mensagem do commit deve representar a alteração realizada. Nesse exemplo,
`docs:` indica uma mudança na documentação.

Após o envio, suas alterações estarão disponíveis no seu Fork.

### 5. Abra um Pull Request

Um Pull Request, também conhecido como PR, permite apresentar suas mudanças ao
projeto original.

No GitHub, abra seu Fork e crie um Pull Request direcionado ao repositório
original da Hurtip e à branch indicada pelo projeto.

Descreva:

- O problema identificado.
- O que foi modificado.
- Por que escolheu essa solução.
- Como verificou o resultado.

Sua contribuição poderá ser revisada antes de ser incorporada ao projeto.

## E quando alguém revisar meu código?

Durante uma revisão, outras pessoas poderão fazer perguntas, identificar
problemas e sugerir mudanças.

Isso faz parte do desenvolvimento coletivo.

Você também pode questionar sugestões, explicar suas decisões e apresentar
outras soluções.

Nem toda contribuição será aceita. Existem prioridades, decisões técnicas,
requisitos de segurança e limitações que precisam ser considerados.

Mesmo assim, podemos aprender durante esse processo.

## A IA também pode ajudar na colaboração

Encontrou uma Issue interessante, mas ainda não compreende o problema?

Experimente perguntar:

> Ajude-me a compreender esta Issue, identificar o que preciso aprender e
> explorar possíveis soluções. Não implemente tudo imediatamente.

Durante o desenvolvimento:

> Explique como minha alteração pode afetar outras funcionalidades e apresente
> as vantagens e limitações da minha abordagem.

Antes de apresentar sua contribuição:

> Revise minhas alterações e me ajude a identificar problemas e situações que
> ainda precisam ser testadas.

Lembre-se:

- Compreenda o código e suas decisões.
- Teste as soluções apresentadas.
- Não informe que realizou testes que ainda não executou.
- Não compartilhe senhas, tokens ou informações confidenciais.

A IA pode ajudar, mas você precisa compreender aquilo que está propondo.

[Explore outras maneiras de utilizar a IA](using-ai.md).

## O conhecimento também merece reconhecimento

Uma contribuição aceita pode fazer parte do histórico de um projeto, registrando
publicamente o trabalho de quem ajudou a construí-lo.

Também estamos desenvolvendo uma proposta de certificação gratuita e
reconhecimento de diferentes experiências:

- Aprendizado de programação e lógica.
- Desenvolvimento de projetos práticos.
- Contribuições técnicas.
- Melhorias na documentação.
- Identificação de problemas e compartilhamento de conhecimento.

Os critérios de avaliação, reconhecimento e emissão dos certificados ainda serão
definidos e discutidos com a comunidade.

Queremos reconhecer aquilo que as pessoas aprendem, compartilham e ajudam a
construir.

## E se eu já tiver experiência?

Você pode desenvolver funcionalidades, criar bibliotecas, investigar problemas,
revisar contribuições ou ajudar quem está começando.

Não queremos separar iniciantes de pessoas experientes. Queremos aproximá-las.

Todos podemos ensinar alguma coisa.

Todos podemos aprender alguma coisa.

## Construa seu portfólio enquanto colabora

Seus programas, bibliotecas, documentações, Issues e Pull Requests podem fazer
parte do seu portfólio.

Não precisa desenvolver algo complexo para começar.

Um pequeno programa acompanhado de uma explicação sobre o problema, suas
decisões e os testes realizados também pode demonstrar seu aprendizado.

Registre suas experiências e compartilhe suas descobertas.

## Explore a Hurtip

Conheça nossos projetos:

- [Organização Hurtip](https://github.com/Hurtip).
- [Código-fonte da linguagem](https://github.com/Hurtip/Hurtip).
- [Hurtip Learning](https://hurtip.github.io/learning/).
- [Vector](https://github.com/Hurtip/vector).
- [Path](https://github.com/Hurtip/path).
- [Issues](https://github.com/Hurtip/Hurtip/issues).
- [Pull Requests](https://github.com/Hurtip/Hurtip/pulls).

Antes de contribuir, conheça nossas orientações:

- [Guia de contribuição](../../CONTRIBUTING.md).
- [Código de conduta](../../CODE_OF_CONDUCT.md).
- [Governança](../../GOVERNANCE.md).
- [Progressão de responsabilidades](../governance/ROLE-PROGRESSION.md).
- [Política de revisão](../governance/REVIEW-POLICY.md).

## Uma etapa termina aqui. A experiência não.

Continue explorando, desenvolvendo projetos e descobrindo novas possibilidades.

- [Lógica de programação](logic/README.md).
- [Desafios de raciocínio lógico](logic/09-challenges.md).
- [Do raciocínio ao código](logic/10-from-logic-to-code.md).

Não queremos que todas as pessoas sigam o mesmo caminho. Queremos que tenham
liberdade para descobrir seus próprios caminhos.

Entregamos o conhecimento, o material, a comunidade e a liberdade para criar.

Não cobramos por isso.

Nossa recompensa é o comprometimento de quem decide aprender, compartilhar
conhecimento e ajudar a manter a Hurtip viva, segura e em constante evolução.

Queremos que seu código também conte a história das pessoas que aprenderam a
programar enquanto ajudavam a construí-la.

O conhecimento é livre. O caminho é seu. A construção é coletiva.

**A Hurtip é do povo. De pessoas, para pessoas.**

---

**Explore. Questione. Experimente. Construa. Compartilhe.**

**Etapa anterior:** [Compartilhando o que você criou](06-publishing.md).

[Voltar ao guia de aprendizado](README.md).

[Explore a Hurtip no GitHub](https://github.com/Hurtip).
