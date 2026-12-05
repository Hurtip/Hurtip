# Governança da Hurtip

## 1. Visão geral

A Hurtip adota um modelo estruturado de governança para manter a qualidade do
código, a consistência do projeto, a segurança e uma colaboração sustentável.

Este documento define os níveis de participação, as responsabilidades de cada
função, os processos de revisão e a autoridade para tomada de decisões.

A governança é baseada em colaboração, revisão técnica, transparência e
delegação clara de responsabilidades.

Os critérios de progressão, requisitos mínimos, procedimentos de avaliação e
condições para promoção estão definidos em
[ROLE-PROGRESSION.md](docs/governance/ROLE-PROGRESSION.md).

As regras e os procedimentos de revisão de código estão definidos em
[REVIEW-POLICY.md](docs/governance/REVIEW-POLICY.md).

## 2. Estrutura de governança

A Hurtip utiliza a seguinte hierarquia:

1. Contributor (Contribuidor)
2. Reviewer (Revisor)
3. Senior Reviewer (Revisor Sênior)
4. Junior Maintainer (Mantenedor Júnior)
5. Senior Maintainer (Mantenedor Sênior)
6. Founder / Lead Maintainer (Fundador / Mantenedor Líder)

Cada nível possui responsabilidades específicas e diferentes graus de
participação na administração do projeto.

O Founder / Lead Maintainer possui a autoridade máxima nas decisões relacionadas
à governança e à direção da Hurtip.

## 3. Responsabilidades e atribuições

### 3.1 Contributor (Contribuidor)

Contribuidores participam do desenvolvimento da Hurtip por meio de sugestões,
correções, melhorias e novas funcionalidades.

Responsabilidades:

- Reportar problemas e sugerir novas funcionalidades.
- Contribuir com código por meio de Pull Requests.
- Seguir os padrões e as diretrizes de contribuição do projeto.
- Apresentar descrições claras das alterações propostas.
- Responder aos comentários e às solicitações durante as revisões.
- Respeitar as políticas de segurança e integridade do repositório.

Contribuidores não possuem acesso direto de escrita à branch protegida `main`.

### 3.2 Reviewer (Revisor)

Revisores são responsáveis por avaliar tecnicamente as contribuições enviadas ao
projeto.

Responsabilidades:

- Revisar Pull Requests.
- Identificar erros, inconsistências e possíveis regressões.
- Avaliar a legibilidade e a manutenção do código.
- Verificar se as alterações seguem os padrões do projeto.
- Solicitar modificações quando necessário.
- Fornecer feedback técnico claro e construtivo.

Os revisores fornecem avaliações e recomendações técnicas, mas não possuem
autoridade automática para integrar alterações à `main`.

### 3.3 Senior Reviewer (Revisor Sênior)

Revisores Sêniores possuem responsabilidades mais amplas na avaliação técnica.

Responsabilidades:

- Realizar revisões aprofundadas de alterações complexas.
- Avaliar decisões arquiteturais e seus impactos a longo prazo.
- Coordenar revisões técnicas quando necessário.
- Orientar outros revisores.
- Avaliar possíveis riscos relacionados à estabilidade e à manutenção do
  projeto.
- Apresentar recomendações técnicas sobre a aprovação de contribuições.

O cargo de Senior Reviewer não concede automaticamente permissão para integrar
alterações à `main`.

### 3.4 Junior Maintainer (Mantenedor Júnior)

Junior Maintainers participam diretamente do desenvolvimento e da manutenção
da Hurtip, sob a orientação da liderança e dos Senior Maintainers.

Responsabilidades:

- Desenvolver funcionalidades e bibliotecas.
- Corrigir bugs e aprimorar implementações existentes.
- Revisar Pull Requests.
- Desenvolver e manter testes automatizados.
- Aprimorar a documentação.
- Identificar e reportar vulnerabilidades.
- Participar de discussões técnicas.
- Auxiliar contribuidores e integrantes da comunidade.

Junior Maintainers recebem permissão `Write` nos repositórios autorizados,
por meio da equipe `junior-maintainers`.

Essa função não concede autoridade administrativa ou autorização para
integrar alterações à branch `main`.

### 3.5 Senior Maintainer (Mantenedor Sênior)

Senior Maintainers possuem responsabilidades ampliadas de manutenção,
coordenação técnica e acompanhamento da qualidade do projeto.

Além das atribuições dos Junior Maintainers, suas responsabilidades incluem:

- Coordenar atividades de desenvolvimento e manutenção.
- Realizar revisões técnicas aprofundadas.
- Avaliar decisões arquiteturais e seus impactos.
- Orientar Junior Maintainers e outros colaboradores.
- Acompanhar a estabilidade e a segurança do projeto.
- Auxiliar no planejamento de funcionalidades e versões.
- Propor melhorias na infraestrutura de desenvolvimento.
- Identificar riscos técnicos e possíveis regressões.

Senior Maintainers recebem permissão `Maintain` nos repositórios autorizados,
por meio da equipe `senior-maintainers`.

Essa função não concede propriedade sobre a organização, acesso
administrativo irrestrito ou autorização para integrar alterações à `main`.

### 3.6 Founder / Lead Maintainer (Fundador / Mantenedor Líder)

O Founder / Lead Maintainer possui a autoridade máxima na governança da Hurtip.

Responsabilidades:

- Definir a direção e os objetivos de longo prazo do projeto.
- Tomar decisões finais sobre mudanças arquiteturais e estratégicas.
- Designar e promover membros da equipe.
- Delegar responsabilidades e permissões no repositório.
- Estabelecer e manter políticas de proteção do repositório.
- Tomar a decisão final sobre a integração de alterações na `main`.
- Resolver divergências relacionadas à governança e situações excepcionais.
- Supervisionar a evolução técnica e organizacional da Hurtip.

O Founder / Lead Maintainer mantém a autoridade final sobre a branch principal e
as decisões estratégicas do projeto.

## 4. Processo de revisão de contribuições

Todas as alterações destinadas à branch `main` devem ser enviadas por meio
de Pull Requests.

O processo geral funciona da seguinte maneira:

1. Um colaborador abre um Pull Request.
2. Um Reviewer ou mantenedor analisa as alterações propostas.
3. Um Senior Reviewer ou Senior Maintainer pode realizar uma avaliação
   técnica adicional.
4. Os mantenedores acompanham as correções, revisões e verificações necessárias.
5. O Founder / Lead Maintainer toma a decisão final e realiza a integração
   na `main`, após o cumprimento das proteções obrigatórias.

O processo pode variar conforme a complexidade, o impacto e o nível de risco da
contribuição.

Uma recomendação de aprovação não representa, por si só, autorização para
integrar uma alteração.

Os procedimentos detalhados de revisão estão definidos em
`docs/governance/REVIEW-POLICY.md`.

## 5. Proteção da branch principal

A branch `main` é considerada a branch estável de integração do projeto.

As seguintes regras devem ser aplicadas:

- Commits diretos na `main` não são permitidos.
- Alterações devem ser enviadas por Pull Requests.
- As revisões obrigatórias devem ser concluídas antes da integração.
- Os testes automatizados e as verificações obrigatórias devem passar.
- Todas as conversas de revisão devem ser resolvidas.
- Pushes forçados e exclusão da branch devem ser restritos.
- As permissões do repositório devem seguir o princípio do menor privilégio
  necessário.

A decisão final e a autorização para integração na `main` pertencem ao
Founder / Lead Maintainer.

Junior Maintainers e Senior Maintainers não possuem autorização para
integrar alterações na branch principal na configuração vigente.

A liderança também deve respeitar os requisitos obrigatórios de revisão,
aprovação e validação estabelecidos pelas regras de proteção.

Alterações nas políticas de segurança e proteção do repositório devem receber
avaliação cuidadosa e, quando possível, revisão independente.

## 6. Segurança e integridade do repositório

Todos os contribuidores e mantenedores devem preservar a integridade do projeto.

As contribuições devem ser avaliadas quanto a:

- Modificações inesperadas em arquivos.
- Scripts ou comandos suspeitos.
- Operações não autorizadas de rede ou sistema de arquivos.
- Exposição de credenciais.
- Riscos relacionados a dependências.
- Possível presença de código malicioso.
- Alterações que possam comprometer a estabilidade do projeto.

Verificações automatizadas podem ajudar a identificar alterações suspeitas, mas
não garantem a detecção de todas as ações maliciosas.

A revisão humana, os testes automatizados e a restrição de permissões do
repositório devem trabalhar em conjunto.

Nenhum colaborador deve ser considerado individualmente responsável por detectar
todas as possíveis ameaças.

## 7. Progressão entre níveis

A progressão entre os níveis de governança é baseada em responsabilidade
demonstrada, qualidade das contribuições e capacidade de assumir novas
atribuições.

Os requisitos mínimos, critérios técnicos, quantidade de contribuições exigidas
e procedimentos de avaliação estão definidos no documento:

[docs/governance/ROLE-PROGRESSION.md](docs/governance/ROLE-PROGRESSION.md)

A progressão não é automática e não depende exclusivamente da quantidade de
commits, Pull Requests ou revisões realizadas.

As promoções devem considerar o histórico de participação, o conhecimento
técnico, a consistência, a confiabilidade e a maturidade do colaborador.

O Founder / Lead Maintainer possui a autoridade final sobre as promoções e
mudanças de função.

A liderança poderá designar diretamente colaboradores para funções
compatíveis com suas capacidades e responsabilidades, mediante avaliação
técnica e de segurança, conforme definido em `ROLE-PROGRESSION.md`.

A posição de Founder / Lead Maintainer não representa uma promoção convencional
dentro da hierarquia.

## 8. Delegação e permissões

Os cargos de governança e as permissões no repositório são relacionados, mas não
representam a mesma coisa.

Possuir determinado cargo não concede automaticamente acesso irrestrito ao
repositório.

As permissões devem ser atribuídas de acordo com as responsabilidades reais de
cada membro e seguindo o princípio do menor privilégio necessário.

O Founder / Lead Maintainer pode delegar, revisar ou revogar responsabilidades e
permissões quando necessário.

A concessão de permissões administrativas deve ser limitada aos membros que
realmente necessitam delas para executar suas funções.

A estrutura de acesso adotada para os mantenedores é:

| Função | Equipe no GitHub | Permissão no repositório |
| --- | --- | --- |
| Junior Maintainer | `junior-maintainers` | Write |
| Senior Maintainer | `senior-maintainers` | Maintain |

A liderança mantém a propriedade da organização por meio da função `Owner`.

Os cargos de Reviewer e Senior Reviewer representam responsabilidades
técnicas e não concedem automaticamente permissões de escrita.

A atribuição de uma função não substitui as regras de proteção do repositório.

A publicação de versões oficiais permanece sob responsabilidade da liderança,
salvo delegação expressa.

Os mantenedores ativos e suas responsabilidades estão registrados em
[MAINTAINERS.md](MAINTAINERS.md).

## 9. Inatividade e manutenção das responsabilidades

A participação na Hurtip pode variar conforme a disponibilidade de cada
colaborador.

A inatividade, isoladamente, não representa uma violação das regras do projeto.

Entretanto, quando um membro deixa de exercer suas responsabilidades por um
período prolongado, suas atribuições e permissões poderão ser reavaliadas.

Essa avaliação poderá resultar em:

- Manutenção do cargo e das permissões.
- Reorganização das responsabilidades.
- Suspensão temporária de determinadas permissões.
- Retorno a uma função com menor nível de atividade.

As decisões devem considerar o contexto, a comunicação com o colaborador e as
necessidades atuais do projeto.

## 10. Promoção, suspensão e remoção de responsabilidades

As mudanças de função e de responsabilidades devem preservar a organização, a
segurança e a continuidade da Hurtip.

### 10.1 Promoção

A promoção de um colaborador deve considerar:

- Atendimento aos critérios definidos em `ROLE-PROGRESSION.md`.
- Qualidade e consistência das contribuições.
- Conhecimento técnico demonstrado.
- Capacidade de assumir novas responsabilidades.
- Confiabilidade e maturidade durante a colaboração.
- Necessidade do projeto para a função pretendida.

A promoção não é automática, mesmo quando os requisitos mínimos são atendidos.

Toda promoção depende de avaliação e aprovação do Founder / Lead Maintainer.

### 10.2 Suspensão de responsabilidades

A suspensão poderá ocorrer quando houver necessidade de proteger o projeto ou
investigar uma situação que comprometa a confiança nas responsabilidades
delegadas.

Entre as situações que podem justificar uma suspensão estão:

- Uso inadequado ou abuso de permissões.
- Indícios de comprometimento da conta ou das credenciais.
- Descumprimento relevante das políticas do projeto.
- Conduta que coloque em risco a integridade do repositório.
- Necessidade de investigação de uma possível violação de segurança.

A suspensão poderá ser temporária e preventiva, especialmente quando houver
risco imediato.

Durante esse período, o acesso poderá ser limitado ao necessário para proteger o
projeto.

### 10.3 Remoção de responsabilidades

A remoção poderá ocorrer quando houver:

- Violação grave ou recorrente das políticas de governança.
- Introdução deliberada de código malicioso.
- Comprometimento intencional da integridade do repositório.
- Exposição ou utilização indevida de credenciais.
- Abuso de autoridade ou de permissões delegadas.
- Conduta que prejudique significativamente o projeto ou seus colaboradores.

A remoção de responsabilidades poderá incluir a retirada de um cargo, a
revogação de permissões ou ambas, conforme a situação.

### 10.4 Reavaliação e retorno

Quando aplicável, um colaborador que tenha sofrido suspensão ou remoção poderá
solicitar uma reavaliação.

A possibilidade de retorno dependerá:

- Da gravidade da situação.
- Das medidas corretivas adotadas.
- Da demonstração de responsabilidade e confiabilidade.
- Da existência de condições seguras para o retorno.

A reavaliação não garante a recuperação automática do cargo ou das permissões
anteriores.

### 10.5 Autoridade para decisões

O Founder / Lead Maintainer possui a autoridade final para aprovar promoções,
suspender ou remover responsabilidades e definir a extensão das permissões
delegadas.

As decisões devem considerar a gravidade dos fatos, as evidências disponíveis e
a necessidade de preservar a integridade da Hurtip.

## 11. Alterações na governança

Este documento poderá ser atualizado conforme a Hurtip evoluir e sua equipe
crescer.

Alterações nas regras de governança devem ser avaliadas cuidadosamente para
preservar a transparência, a integridade do projeto e a clareza na tomada de
decisões.

O Founder / Lead Maintainer possui a autoridade final sobre as alterações na
governança da Hurtip.
