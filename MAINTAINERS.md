# Maintainers da Hurtip

A Hurtip é uma linguagem de programação independente, experimental e de código
aberto, construída por meio da colaboração, da curiosidade e do desenvolvimento
contínuo.

Este documento estabelece a estrutura de manutenção, os papéis, as
responsabilidades e as permissões dos maintainers do projeto.

## Liderança do projeto

| Nome       | Função                          | GitHub                                     |
| ---------- | ------------------------------- | ------------------------------------------ |
| João Vitor | Founder / Lead Maintainer | [@joao01020](https://github.com/joao01020) |

A liderança é responsável pela direção técnica, pela governança, pela segurança
e pela continuidade do projeto.

Suas responsabilidades incluem:

- Definir a direção técnica e estratégica da linguagem.
- Coordenar decisões de arquitetura.
- Gerenciar acessos e permissões.
- Estabelecer políticas de segurança.
- Coordenar a integração de alterações na branch principal.
- Gerenciar a publicação de versões oficiais.
- Orientar e acompanhar os maintainers.
- Preservar os princípios e a identidade do projeto.

## Maintainers ativos

### Junior Maintainers

| GitHub | Função |
| --- | --- |
| [@J9OOOO](https://github.com/J9OOOO) | Junior Maintainer |

### Senior Maintainers

Nenhum maintainer atribuído no momento.

## Estrutura de manutenção

A Hurtip possui dois níveis de manutenção, organizados de acordo com as
responsabilidades, a experiência no projeto e o nível de acesso necessário.

| Função               | Equipe no GitHub     | Nível de acesso |
| -------------------- | -------------------- | --------- |
| Junior Maintainer    | `junior-maintainers` | Write     |
| Senior Maintainer    | `senior-maintainers` | Maintain  |
| Lead Maintainer | Liderança do projeto | Owner (organização) |

A função `Owner` corresponde à propriedade da organização no GitHub,
enquanto `Write` e `Maintain` são permissões atribuídas no repositório.

Os níveis de manutenção representam responsabilidades dentro da Hurtip e não
necessariamente o nível de experiência profissional de cada integrante.

### Junior Maintainers

Os Junior Maintainers são responsáveis pelo desenvolvimento de funcionalidades,
correção de bugs, revisão de código e manutenção da Hurtip, sob a orientação da
equipe principal do projeto.

Suas responsabilidades incluem:

- Desenvolver novas funcionalidades e bibliotecas.
- Corrigir bugs e aprimorar implementações existentes.
- Criar e manter testes automatizados.
- Revisar Pull Requests.
- Aprimorar a documentação.
- Identificar e reportar problemas técnicos e vulnerabilidades.
- Participar de discussões sobre a evolução da linguagem.
- Auxiliar colaboradores e integrantes da comunidade.

Os integrantes dessa equipe possuem permissão `Write` nos repositórios aos quais
foram autorizados.

Equipe:
[@Hurtip/junior-maintainers](https://github.com/orgs/Hurtip/teams/junior-maintainers)

### Senior Maintainers

Os Senior Maintainers são responsáveis pela manutenção avançada da Hurtip,
revisão técnica de contribuições, participação nas decisões de arquitetura e
acompanhamento da qualidade e segurança do projeto.

Além das responsabilidades dos Junior Maintainers, suas atribuições incluem:

- Participar de decisões técnicas e arquiteturais.
- Revisar contribuições de maior complexidade.
- Propor melhorias na infraestrutura de desenvolvimento.
- Acompanhar a qualidade, estabilidade e segurança do código.
- Orientar Junior Maintainers e novos colaboradores.
- Auxiliar no planejamento de funcionalidades e versões.
- Identificar riscos técnicos e possíveis regressões.
- Coordenar iniciativas de desenvolvimento e manutenção.

Os integrantes dessa equipe possuem permissão `Maintain` nos repositórios aos
quais foram autorizados.

Equipe:
[@Hurtip/senior-maintainers](https://github.com/orgs/Hurtip/teams/senior-maintainers)

## Permissões

As permissões dos maintainers são concedidas de acordo com suas
responsabilidades e com o princípio do menor privilégio.

A função de maintainer não concede automaticamente acesso administrativo ou
propriedade sobre a organização.

| Atividade autorizada pela governança                 | Junior | Senior | Liderança |
| --------------------------------------------------- | :----: | :----: | :-------: |
| Criar branches de desenvolvimento                   |  Sim   |  Sim   |    Sim    |
| Enviar commits em branches não protegidas           |  Sim   |  Sim   |    Sim    |
| Abrir Pull Requests                                 |  Sim   |  Sim   |    Sim    |
| Revisar Pull Requests                               |  Sim   |  Sim   |    Sim    |
| Gerenciar issues                                    |  Sim   |  Sim   |    Sim    |
| Participar de decisões de arquitetura               |  Sim   |  Sim   |    Sim    |
| Gerenciar determinadas configurações do repositório |  Não   |  Sim   |    Sim    |
| Integrar alterações na `main`                       |  Não   |  Não   |    Sim    |
| Alterar regras de proteção                          |  Não   |  Não   |    Sim    |
| Gerenciar acessos administrativos                   |  Não   |  Não   |    Sim    |
| Publicar versões oficiais autorizadas               |  Não   |  Não   |    Sim    |
| Excluir ou transferir repositórios                  |  Não   |  Não   |    Sim    |

A tabela representa as autorizações estabelecidas pela governança da Hurtip,
não necessariamente todas as capacidades técnicas disponíveis em cada
nível de acesso do GitHub.

As permissões efetivas estão sujeitas às regras de proteção, políticas de
segurança e configurações estabelecidas pela organização.

A integração de alterações na branch principal permanece sob responsabilidade da
liderança do projeto e deve respeitar os requisitos de revisão e validação
aplicáveis.

A publicação de versões oficiais é uma responsabilidade exclusiva da liderança,
salvo delegação expressa.

A capacidade técnica de criar ou editar releases no GitHub não representa
autorização para publicar versões oficiais.

A proteção de tags e as permissões de publicação devem ser avaliadas
separadamente.

## Fluxo de desenvolvimento

Todas as alterações destinadas à branch principal (`main`) devem respeitar o
processo de contribuição e revisão estabelecido pelo projeto.

Os maintainers devem:

- Desenvolver alterações em branches separadas.
- Submeter alterações por meio de Pull Requests.
- Descrever claramente as alterações propostas.
- Garantir que os testes automatizados sejam aprovados.
- Respeitar as regras de revisão e responsabilidade pelo código.
- Considerar os impactos das alterações sobre a estabilidade, segurança e
  compatibilidade da linguagem.
- Não contornar os mecanismos de segurança estabelecidos.

A aprovação de um Pull Request não concede automaticamente autorização para
integrá-lo à branch principal.

As contribuições dos maintainers estão sujeitas aos mesmos critérios de
qualidade, revisão e segurança aplicáveis às demais contribuições.

## Progressão entre níveis

A progressão de Junior Maintainer para Senior Maintainer será avaliada pela
liderança do projeto, considerando:

- Qualidade e consistência das contribuições.
- Conhecimento da arquitetura e do funcionamento da Hurtip.
- Autonomia na resolução de problemas técnicos.
- Participação nas revisões de código.
- Responsabilidade com a segurança do projeto.
- Comunicação e colaboração com a comunidade.
- Comprometimento com a manutenção e a evolução da linguagem.

Não existe um período mínimo obrigatório para a progressão.

A avaliação considera a participação, a responsabilidade e a confiança
desenvolvida ao longo das contribuições, e não apenas a quantidade de commits ou
o tempo de participação no projeto.

## Segurança

Todos os maintainers devem:

- Utilizar autenticação segura de dois fatores.
- Proteger suas credenciais e tokens de acesso.
- Nunca incluir senhas, chaves privadas ou informações sensíveis no código.
- Revisar cuidadosamente dependências e códigos provenientes de terceiros.
- Comunicar imediatamente suspeitas de incidentes de segurança.
- Não compartilhar credenciais ou acessos individuais.
- Não realizar alterações não autorizadas nas configurações de segurança ou na
  infraestrutura de publicação.
- Respeitar os mecanismos de análise, revisão e validação automatizada.

Vulnerabilidades devem ser comunicadas de maneira responsável, evitando sua
divulgação pública antes que uma solução adequada seja disponibilizada.

As orientações para comunicação de vulnerabilidades estão disponíveis na
política de segurança do projeto: [SECURITY.md](SECURITY.md).

## Gerenciamento de acesso

As permissões são atribuídas de acordo com a função de cada maintainer e com as
necessidades do projeto.

Os acessos poderão ser revisados, ajustados ou revogados quando necessário para
preservar a segurança e a integridade da Hurtip, de seus colaboradores e
usuários.

A participação em uma equipe de manutenção não concede automaticamente acesso
aos demais repositórios da organização.

Qualquer maintainer poderá deixar voluntariamente sua função a qualquer momento.

O encerramento de uma função de manutenção não impede que a pessoa continue
contribuindo com o projeto como integrante da comunidade.

## Comunidade

A Hurtip valoriza a colaboração aberta, a curiosidade técnica, a experimentação,
o diálogo construtivo e o respeito mútuo.

Todos os colaboradores são incentivados a experimentar, propor melhorias,
questionar implementações existentes e participar da evolução da linguagem,
independentemente de sua função.

A estrutura de manutenção existe para organizar responsabilidades, preservar a
qualidade do código e garantir a continuidade do projeto, não para estabelecer
uma hierarquia de importância entre os colaboradores.

Ser maintainer é assumir uma responsabilidade com o projeto, não uma posição de
autoridade sobre a comunidade.
