# 07 — Você também pode fazer parte disso

Talvez você tenha chegado até aqui sem nunca ter escrito uma linha de código
antes.

Talvez já conhecesse programação e estivesse apenas explorando uma linguagem
diferente.

Independentemente de onde começou, você tem algo a acrescentar.

A Hurtip é um projeto open source, experimental e independente.

Existem ideias para explorar, problemas para resolver e possibilidades que ainda
não descobrimos.

Você também pode participar disso.

## Não precisa saber programar para contribuir

Imagine que estamos desenvolvendo uma biblioteca relacionada à eletrônica.

Uma pessoa que trabalha com eletrônica pode conhecer uma solução que ainda não
foi considerada pelos desenvolvedores.

Mesmo sem saber escrever código, seu conhecimento pode ajudar a resolver um
problema complexo.

Isso também acontece com matemática, música, design, mecânica e diversas outras
áreas.

Às vezes, o que parece simples para você pode ser uma descoberta importante para
outra pessoa.

A programação é uma ferramenta.

O conhecimento que utilizamos para resolver problemas pode vir de qualquer
lugar.

## Existem diferentes maneiras de participar

Uma contribuição não precisa começar com código.

Você pode:

- Compartilhar uma ideia.
- Fazer uma pergunta.
- Identificar um problema.
- Sugerir uma funcionalidade.
- Melhorar uma explicação.
- Escrever documentação.
- Criar exemplos.
- Testar funcionalidades.
- Desenvolver programas e bibliotecas.
- Ajudar outras pessoas a aprender.

Todas essas experiências podem ajudar a Hurtip a evoluir.

Não precisamos saber tudo para começar a colaborar.

## Encontrou alguma coisa interessante?

Durante seus experimentos, talvez você tenha percebido que alguma funcionalidade
poderia funcionar de outra maneira.

Ou encontrou uma dificuldade que outras pessoas também poderiam encontrar.

Você pode compartilhar isso com a comunidade.

No GitHub, utilizamos Issues para registrar problemas, propostas e discussões
relacionadas ao desenvolvimento.

[Explore as Issues da Hurtip](https://github.com/Hurtip/Hurtip/issues)

Antes de abrir uma nova Issue, tente verificar se alguém já apresentou uma ideia
semelhante.

Talvez você possa participar de uma discussão que já está acontecendo.

## Como compartilhar uma ideia?

Não precisa apresentar uma solução completa.

Você pode começar explicando:

- O que estava tentando fazer?
- Qual dificuldade encontrou?
- O que gostaria que fosse possível?
- Por que essa ideia poderia ser útil?

Imagine que você está desenvolvendo um programa relacionado à geometria e
percebeu que uma biblioteca poderia oferecer uma nova função.

Você pode apresentar essa necessidade, explicar seu contexto e discutir
possibilidades.

Outras pessoas poderão contribuir com conhecimentos que complementam os seus.

Uma ideia pode ser o começo de uma colaboração.

## E se eu quiser desenvolver uma funcionalidade?

Você não precisa começar modificando toda a linguagem.

Pode escolher uma pequena responsabilidade dentro de um projeto existente.

Uma função, um teste, um exemplo ou uma melhoria na documentação.

Antes de começar, converse com os responsáveis pelo projeto.

Tente compreender:

- Qual problema precisa ser resolvido?
- Existe alguma implementação em andamento?
- Quais comportamentos são esperados?
- Como podemos validar a solução?
- Existem orientações para contribuir?

Isso ajuda a evitar trabalho duplicado e permite que outras pessoas participem
das decisões.

## Vamos conhecer o Fork?

Imagine que encontramos um projeto open source e queremos experimentar algumas
mudanças.

O GitHub permite criar um Fork.

Um Fork é uma cópia de um repositório associada à sua conta.

Você pode utilizar essa cópia para explorar o código, desenvolver mudanças e
propor contribuições ao projeto original.

Para experimentar:

1. Abra o repositório do projeto.
2. Selecione a opção Fork.
3. Crie uma cópia na sua conta.
4. Clone essa cópia para seu computador.

Vamos utilizar a Hurtip como exemplo:

```bash
git clone https://github.com/SEU-USUARIO/Hurtip.git Hurtip-contribution

cd Hurtip-contribution
```

Substitua `SEU-USUARIO` pelo seu nome de usuário.

Se o diretório `Hurtip-contribution` já existir, escolha outro nome.

Agora temos uma cópia independente para experimentar.

## Vamos criar um espaço para nossas mudanças?

Antes de modificar o código, podemos criar uma branch.

Uma branch permite desenvolver mudanças separadamente da linha principal do
projeto.

```bash
git switch -c docs/improve-example
```

Nesse exemplo, estamos criando uma branch para melhorar algum exemplo da
documentação.

O nome da branch pode representar aquilo que pretendemos desenvolver.

Agora podemos realizar nossas mudanças.

Imagine que encontramos uma explicação que poderia ser mais clara para quem está
começando.

Podemos melhorar essa explicação, revisar o resultado e registrar a alteração.

## Como registramos uma contribuição?

Depois de modificar algum arquivo, execute:

```bash
git status
git diff
```

Observe o que foi alterado.

Se estiver satisfeito com as mudanças, selecione o arquivo correspondente.

Por exemplo:

```bash
git add docs/beginners/02-first-program.md
```

Registre a alteração:

```bash
git commit -m "docs: improve beginner programming example"
```

Agora envie sua branch para seu Fork:

```bash
git push -u origin docs/improve-example
```

Sua alteração estará disponível no GitHub.

Mas ainda não faz parte do projeto original.

Precisamos apresentar nossa proposta.

## O que é um Pull Request?

Um Pull Request, também conhecido como PR, permite propor mudanças de uma branch
para outra.

Podemos utilizá-lo para apresentar uma contribuição ao projeto original.

No GitHub, abra seu Fork e procure a opção para criar um Pull Request.

Verifique se o destino é o repositório original da Hurtip e a branch indicada
pelo projeto.

Descreva o que você modificou e por quê.

Você pode explicar:

- Qual problema identificou.
- O que foi modificado.
- Por que escolheu essa abordagem.
- Como verificou o resultado.
- Quais dúvidas ainda possui.

Não precisa escrever algo enorme.

O importante é permitir que outras pessoas compreendam sua contribuição.

## E quando alguém revisar meu código?

Uma contribuição pode passar por um processo de revisão.

Outras pessoas poderão fazer perguntas, identificar problemas ou sugerir
mudanças.

Isso não significa que você não sabe programar.

A revisão permite discutir decisões e investigar possibilidades que talvez não
tenhamos considerado.

Você também pode questionar uma sugestão, explicar seu raciocínio ou apresentar
outra solução.

Uma contribuição pode ser modificada várias vezes antes de ser aceita.

E nem toda proposta será incorporada ao projeto.

Existem decisões técnicas, prioridades e limitações que precisam ser
consideradas.

Mesmo assim, a discussão pode gerar conhecimento para todos os envolvidos.

## A IA também pode ajudar na colaboração

Imagine que você encontrou uma Issue interessante, mas ainda não compreende
completamente o problema.

Experimente perguntar:

> Estou começando a colaborar com um projeto open source. Ajude-me a entender
> esta Issue, identificar os conceitos que preciso aprender e explorar possíveis
> soluções. Não implemente tudo imediatamente.

Durante o desenvolvimento:

> Ajude-me a compreender esta parte do projeto. Quero identificar suas
> responsabilidades e entender como minha mudança pode afetar outras
> funcionalidades.

Antes de apresentar uma contribuição:

> Revise minhas alterações e me ajude a identificar problemas, limitações e
> situações que ainda precisam ser testadas. Quero compreender cada sugestão.

A IA pode ajudar você a lidar com problemas complexos.

Mas é importante compreender as mudanças que está propondo e conseguir explicar
suas decisões.

Não envie uma contribuição apenas porque a IA afirmou que ela funciona.

Investigue, teste e converse com a comunidade.

## Vamos colaborar com uma biblioteca?

Imagine que você começou aprendendo lógica de programação através da Hurtip.

Durante seus experimentos, desenvolveu uma função que poderia ser útil para uma
biblioteca existente.

Você pode compartilhar essa ideia, discutir sua implementação e trabalhar na
funcionalidade.

Não precisa construir a biblioteca inteira.

Uma pequena parte pode ser sua contribuição.

Talvez você desenvolva uma função matemática.

Talvez escreva testes que revelem um problema.

Talvez sua experiência em outra área ajude a encontrar uma solução diferente.

O resultado do seu aprendizado poderá fazer parte de um projeto utilizado por
outras pessoas.

## O conhecimento também merece reconhecimento

Queremos construir uma comunidade que valorize o aprendizado e a participação
das pessoas.

Uma contribuição aceita pode fazer parte do histórico de um projeto, registrando
publicamente o trabalho de quem ajudou a construí-lo.

Também queremos explorar a possibilidade de oferecer certificados gratuitos de
aprendizado e reconhecimento pelas contribuições aceitas.

A ideia é reconhecer diferentes experiências:

- Conclusão de etapas de aprendizado.
- Desenvolvimento de projetos práticos.
- Contribuições técnicas.
- Melhorias na documentação.
- Identificação de problemas.
- Ideias que ajudaram o projeto a evoluir.

Essa proposta ainda está em desenvolvimento.

Os critérios de avaliação, reconhecimento e emissão dos certificados serão
definidos e discutidos com a comunidade.

Queremos que a Hurtip reconheça as pessoas que aprendem, compartilham
conhecimento e participam da sua construção.

## E se eu já tiver experiência?

Você também pode fazer parte disso.

Pode explorar a arquitetura da linguagem, desenvolver funcionalidades, criar
bibliotecas, investigar problemas ou propor novas possibilidades.

Também pode ajudar pessoas que estão começando.

Compartilhar uma explicação, revisar uma contribuição ou discutir uma solução
são maneiras de participar.

Não queremos criar uma separação entre quem está aprendendo e quem já possui
experiência.

Queremos aproximar essas pessoas.

Todos podemos ensinar alguma coisa.

Todos podemos aprender alguma coisa.

## Construa seu portfólio enquanto colabora

Participar de projetos open source permite compartilhar experiências reais de
desenvolvimento.

Seu perfil pode reunir:

- Projetos independentes.
- Bibliotecas que desenvolveu.
- Issues que ajudou a investigar.
- Pull Requests que apresentou.
- Contribuições aceitas.
- Documentações que escreveu.
- Discussões técnicas das quais participou.

Essas experiências também podem fazer parte do seu portfólio.

Você poderá apresentar não apenas aquilo que construiu, mas como participou da
resolução de problemas reais.

## Explore a Hurtip

Conheça os projetos, investigue o código e descubra o que está acontecendo na
comunidade.

- [Organização Hurtip](https://github.com/Hurtip)
- [Código-fonte da linguagem](https://github.com/Hurtip/Hurtip)
- [Vector](https://github.com/Hurtip/vector)
- [Path](https://github.com/Hurtip/path)
- [Issues](https://github.com/Hurtip/Hurtip/issues)
- [Pull Requests](https://github.com/Hurtip/Hurtip/pulls)

Antes de contribuir, conheça também nossas orientações:

- [Guia de contribuição](../../CONTRIBUTING.md)
- [Código de conduta](../../CODE_OF_CONDUCT.md)
- [Governança](../../GOVERNANCE.md)
- [Progressão de responsabilidades](../governance/ROLE-PROGRESSION.md)
- [Política de revisão](../governance/REVIEW-POLICY.md)

Esses documentos ajudam a compreender como organizamos o desenvolvimento e a
colaboração.

## O guia termina aqui. A experiência não.

Durante este guia, exploramos programação, inteligência artificial, investigação
de problemas, desenvolvimento de bibliotecas e colaboração.

Mas ainda existem muitas possibilidades.

Você pode continuar aprendendo, explorar outras linguagens, desenvolver seus
próprios projetos ou participar da construção da Hurtip.

Não queremos que todas as pessoas sigam exatamente o mesmo caminho.

Queremos que tenham liberdade para descobrir seus próprios caminhos.

A Hurtip é independente, experimental e open source.

Queremos que seu código também conte a história das pessoas que aprenderam a
programar enquanto ajudavam a construí-la.

A Hurtip é do povo.

E você também pode fazer parte disso.

---

**Explore. Questione. Experimente. Construa. Compartilhe.**

**Etapa anterior:** [Compartilhando o que você criou](06-publishing.md)

[Voltar ao guia para iniciantes](README.md)

[Explore a Hurtip no GitHub](https://github.com/Hurtip)
