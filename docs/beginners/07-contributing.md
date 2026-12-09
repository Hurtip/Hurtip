# 07 — Construa com a gente

Até aqui, aprendemos a pensar sobre problemas, desenvolver programas, investigar
erros, criar bibliotecas e compartilhar projetos.

Mas e se pudéssemos utilizar tudo isso para construir alguma coisa juntos?

A Hurtip é um projeto open source, experimental e independente.

Existem problemas para resolver, ideias para explorar e possibilidades que ainda
não descobrimos.

Você também pode fazer parte disso.

## Não precisa saber programar para contribuir

Imagine que estamos desenvolvendo uma biblioteca de eletrônica.

Uma pessoa que conhece eletrônica pode apresentar uma solução que ainda não foi
considerada pelos desenvolvedores.

Mesmo sem saber programar.

Isso também acontece com matemática, música, design, mecânica e diversas outras
áreas.

A programação é uma ferramenta.

O conhecimento que utilizamos para resolver problemas pode vir de qualquer
lugar.

Você pode contribuir:

- Compartilhando ideias e conhecimentos.
- Identificando problemas.
- Sugerindo funcionalidades.
- Melhorando a documentação.
- Testando programas e bibliotecas.
- Desenvolvendo novos recursos.
- Ajudando outras pessoas a aprender.

O que parece simples para você pode ser uma descoberta importante para outra
pessoa.

## Aprenda enquanto contribui

Lembra da biblioteca que desenvolvemos nos capítulos anteriores?

Ela poderia crescer, receber novas funções e ser utilizada por outros projetos.

Durante seus estudos, você também poderá encontrar uma dificuldade, descobrir um
bug ou perceber que alguma funcionalidade ainda não existe.

Essas descobertas podem dar origem a novas contribuições.

Não precisa terminar todo o material para começar a colaborar.

Você pode aprender enquanto ajuda a construir aquilo que está utilizando.

## Encontrou um problema ou teve uma ideia?

Utilizamos as Issues do GitHub para registrar problemas, propostas e discussões.

Uma Issue pode começar com uma pergunta:

- Por que esse código não funciona?
- Podemos acrescentar essa funcionalidade?
- Existe uma maneira mais simples de fazer isso?
- Como podemos melhorar esta explicação?

Antes de criar uma Issue, verifique se alguém já compartilhou algo semelhante.

[Explore as Issues da Hurtip](https://github.com/Hurtip/Hurtip/issues).

Ao compartilhar sua descoberta, procure explicar o que estava tentando fazer e
por que isso seria importante.

Não precisa apresentar uma solução completa.

## Não sabe com o que contribuir?

Comece explorando aquilo que desperta sua curiosidade.

| Se você gosta de... | Poderia explorar...                                  |
| ------------------- | ---------------------------------------------------- |
| Matemática          | Funções e bibliotecas matemáticas.                   |
| Eletrônica          | Cálculos e ferramentas para circuitos.               |
| Jogos               | Sistemas de pontuação e outras funcionalidades.      |
| Cibersegurança      | Validação de informações e ferramentas de segurança. |
| Organização         | Ferramentas para arquivos e diretórios.              |
| Design              | Identidade visual e materiais da comunidade.         |
| Educação            | Documentação, exemplos e desafios.                   |
| Programação         | Funcionalidades, testes e bibliotecas.               |

Essas são apenas algumas possibilidades.

Talvez a Hurtip ainda não possua os recursos necessários para desenvolver sua
ideia.

Podemos investigar juntos o que precisa ser implementado.

Uma limitação também pode ser uma oportunidade de contribuição.

## Vamos escolher uma pequena contribuição?

Imagine que encontramos uma explicação na documentação que poderia ser mais
clara.

Podemos começar por ela.

Antes de modificar alguma coisa, procure compreender:

- Qual problema queremos resolver?
- Alguém já está trabalhando nisso?
- Qual resultado esperamos?
- Como podemos verificar nossa contribuição?

Converse com a comunidade e compartilhe aquilo que pretende desenvolver.

Não precisamos resolver tudo de uma vez.

Uma pequena contribuição também pode fazer diferença.

## Como podemos contribuir com um projeto open source?

No capítulo anterior, aprendemos a utilizar Git e GitHub para compartilhar
nossos projetos.

Agora vamos utilizar essas ferramentas para colaborar com um projeto existente.

Conheceremos três novos conceitos:

| Conceito     | O que permite fazer?                            |
| ------------ | ----------------------------------------------- |
| Fork         | Criar uma cópia de um repositório na sua conta. |
| Branch       | Desenvolver alterações separadamente.           |
| Pull Request | Apresentar suas alterações ao projeto original. |

Vamos experimentar?

## Criando nosso primeiro Fork

Acesse o repositório da Hurtip:

[Hurtip no GitHub](https://github.com/Hurtip/Hurtip).

Procure a opção `Fork` e crie uma cópia do repositório na sua conta.

Agora você possui sua própria cópia do projeto no GitHub.

Podemos baixar essa cópia para o computador.

Abra um terminal na pasta onde deseja guardar o projeto e execute:

```bash
git clone https://github.com/SEU-USUARIO/Hurtip.git Hurtip-contribution
```

Substitua `SEU-USUARIO` pelo seu nome de usuário no GitHub.

Depois:

```bash
cd Hurtip-contribution
```

O comando `git clone` permite baixar um repositório Git para o computador.

Abra a pasta `Hurtip-contribution` no VS Code.

## Criando uma branch

Imagine que queremos melhorar um exemplo na documentação.

Podemos criar um espaço separado para desenvolver essa alteração.

```bash
git switch -c docs/improve-example
```

Acabamos de criar uma branch.

Uma branch permite desenvolver mudanças sem modificar diretamente a linha
principal do projeto.

Podemos imaginar algo assim:

```text
main
  |
  |-------------------->
  |
  └── docs/improve-example
              |
              └── Nossa contribuição
```

Agora podemos modificar os arquivos relacionados à nossa proposta.

Antes de criar uma branch, consulte as orientações do projeto.

Cada projeto pode possuir suas próprias convenções e formas de organização.

## Vamos revisar o que modificamos?

Como já aprendemos, podemos utilizar:

```bash
git status
git diff
```

Observe quais arquivos foram modificados e quais alterações realizamos.

Imagine que melhoramos um exemplo no capítulo sobre nossos primeiros programas.

```bash
git add docs/beginners/02-first-program.md
```

Selecione apenas os arquivos relacionados à sua contribuição.

Depois, revise:

```bash
git diff --staged
```

Também podemos verificar alguns problemas de formatação nas alterações:

```bash
git diff --staged --check
```

Tudo certo?

## Registrando nossa contribuição

Vamos criar um commit:

```bash
git commit -m "docs: improve beginner programming example"
```

Utilizamos `docs:` para indicar que estamos registrando uma alteração na
documentação.

A mensagem deve representar aquilo que realmente modificamos.

Agora envie sua branch ao GitHub:

```bash
git push -u origin docs/improve-example
```

Nossa contribuição está disponível no nosso Fork.

Mas ainda não faz parte do repositório original da Hurtip.

## Apresentando nossa contribuição

Acesse seu Fork no GitHub.

Procure a opção para criar um Pull Request.

Um Pull Request, também conhecido como PR, permite apresentar nossas alterações
ao projeto original.

Verifique se está direcionando sua contribuição ao repositório da Hurtip e à
branch indicada nas orientações do projeto.

Ao escrever a descrição, procure explicar:

- Qual problema identificou.
- O que modificou.
- Por que escolheu essa solução.
- Como verificou o resultado.

Não precisa utilizar palavras complicadas.

O importante é permitir que outras pessoas compreendam sua contribuição.

## Como funciona esse processo?

```text
Projeto original
       |
      Fork
       |
      Clone
       |
     Branch
       |
  Desenvolver
       |
 Revisar e testar
       |
     Commit
       |
      Push
       |
 Pull Request
       |
     Revisão
       |
 Possível integração
```

Não precisa memorizar todas essas etapas.

Com o tempo, elas começarão a fazer parte do seu processo de desenvolvimento.

## E se alguém sugerir mudanças?

Durante uma revisão, outras pessoas poderão fazer perguntas, identificar
problemas ou apresentar sugestões.

Isso faz parte do desenvolvimento coletivo.

Você também pode:

- Explicar suas decisões.
- Questionar uma sugestão.
- Apresentar outra solução.
- Pedir ajuda para compreender um problema.

Caso precise modificar sua contribuição, continue trabalhando na mesma branch.

Registre as novas alterações e envie novamente ao GitHub.

O Pull Request será atualizado.

Nem toda contribuição será aceita.

Existem decisões técnicas, prioridades, requisitos de segurança e limitações que
precisam ser considerados.

Uma contribuição não aceita também pode proporcionar uma experiência de
aprendizado.

## Podemos colaborar com a ajuda da IA?

Como já vimos, a IA pode nos ajudar a compreender problemas e explorar soluções.

Encontrou uma Issue interessante?

Experimente:

> Estou aprendendo programação e quero contribuir com este projeto open source.
>
> Ajude-me a compreender esta Issue, identificar os conhecimentos necessários e
> explorar possíveis soluções.
>
> Não implemente tudo imediatamente. Quero participar das decisões e desenvolver
> uma parte de cada vez.

Durante o desenvolvimento, podemos perguntar:

> Como minha alteração pode afetar outras partes do projeto?

Antes de apresentar uma contribuição:

> Ajude-me a revisar minhas alterações e identificar situações que ainda
> precisam ser testadas.

Lembre-se:

- Compreenda aquilo que está propondo.
- Consulte as orientações do projeto.
- Teste suas alterações.
- Não informe que realizou testes que não executou.
- Não compartilhe informações confidenciais.

A IA pode participar do processo, mas você precisa compreender suas decisões.

## Seu aprendizado também faz parte do seu portfólio

Lembra dos projetos que desenvolvemos?

Seus programas, bibliotecas, documentações, Issues e Pull Requests podem
demonstrar aquilo que você está aprendendo.

Não precisa criar algo complexo.

Um pequeno projeto pode apresentar:

- Sua capacidade de identificar problemas.
- As soluções que desenvolveu.
- As decisões que tomou.
- Os testes que realizou.
- Sua capacidade de colaborar.

Seu portfólio também pode contar a história do seu aprendizado.

## O conhecimento merece reconhecimento

Uma contribuição incorporada ao projeto pode fazer parte de seu histórico,
registrando o trabalho de quem ajudou a construí-lo.

Também estamos explorando uma proposta de certificação gratuita e reconhecimento
de diferentes experiências:

- Aprendizado de lógica e programação.
- Desenvolvimento de projetos.
- Contribuições técnicas.
- Melhorias na documentação.
- Identificação de problemas.
- Compartilhamento de conhecimento.

Essa proposta ainda está em desenvolvimento.

Os critérios de avaliação, reconhecimento e emissão dos certificados serão
discutidos e definidos com a comunidade.

Queremos reconhecer aquilo que as pessoas aprendem, compartilham e ajudam a
construir.

## E se você já tiver experiência?

Talvez você já desenvolva programas, trabalhe com outras linguagens ou possua
conhecimentos em alguma área.

Você também pode participar.

Pode criar bibliotecas, desenvolver funcionalidades, investigar problemas,
revisar contribuições ou ajudar quem está começando.

Não queremos separar iniciantes de pessoas experientes.

Queremos aproximá-las.

Todos podemos ensinar alguma coisa.

Todos podemos aprender alguma coisa.

## Conheça nossos projetos

A Hurtip não se limita ao interpretador da linguagem.

Existem outras possibilidades para explorar.

| Projeto         | Conheça                                                                 |
| --------------- | ----------------------------------------------------------------------- |
| Hurtip          | [Código-fonte da linguagem](https://github.com/Hurtip/Hurtip)           |
| Hurtip Learning | [Material de aprendizado](https://hurtip.github.io/learning/)           |
| Vector          | [Biblioteca experimental de vetores](https://github.com/Hurtip/vector)  |
| Path            | [Biblioteca de manipulação de caminhos](https://github.com/Hurtip/path) |

Você também pode explorar:

- [Organização Hurtip](https://github.com/Hurtip).
- [Issues](https://github.com/Hurtip/Hurtip/issues).
- [Pull Requests](https://github.com/Hurtip/Hurtip/pulls).

Talvez sua próxima ideia dê origem a outro projeto.

## Conheça nossas orientações

Construir coletivamente também exige organização, respeito e responsabilidade.

Antes de contribuir, conheça:

- [Guia de contribuição](../../CONTRIBUTING.md).
- [Código de conduta](../../CODE_OF_CONDUCT.md).
- [Governança](../../GOVERNANCE.md).
- [Progressão de responsabilidades](../governance/ROLE-PROGRESSION.md).
- [Política de revisão](../governance/REVIEW-POLICY.md).

Essas orientações ajudam a manter o projeto organizado, seguro e independente.

## Qual será seu próximo passo?

Agora você pode escolher o que gostaria de explorar.

- [ ] Desenvolver um projeto próprio.
- [ ] Criar uma biblioteca.
- [ ] Compartilhar uma ideia.
- [ ] Investigar um possível problema.
- [ ] Melhorar uma documentação.
- [ ] Realizar minha primeira contribuição.
- [ ] Ajudar outra pessoa a aprender.

Não existe uma escolha obrigatória.

Continue seguindo sua curiosidade.

## Uma etapa termina aqui. A experiência não.

Começamos tentando compreender como resolver pequenos problemas.

Aprendemos a organizar instruções, desenvolver programas, investigar erros,
criar bibliotecas e compartilhar conhecimento.

Agora você possui ferramentas para continuar descobrindo seus próprios caminhos.

Não queremos que todas as pessoas desenvolvam os mesmos projetos.

Queremos que tenham liberdade para criar aquilo que desejam.

Oferecemos o conhecimento, o material, a comunidade e a liberdade para criar.

Não cobramos por isso.

Contribuir também é uma escolha.

Queremos construir uma comunidade de pessoas que aprendem, compartilham
conhecimento e ajudam a manter a Hurtip viva, segura e independente.

Que seu código também possa contar parte dessa história.

O conhecimento é livre. O caminho é seu. A construção é coletiva.

**A Hurtip é do povo. De pessoas, para pessoas.**

[Explore a Hurtip no GitHub](https://github.com/Hurtip){ .md-button
.md-button--primary }

---

[Anterior: Compartilhando o que você criou](06-publishing.md) |
[Voltar ao início](WELCOME.md)
