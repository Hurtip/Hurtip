# Política de Revisão de Código

Esta política define como as contribuições da Hurtip devem ser analisadas antes
de serem integradas à branch `main`.

O objetivo é manter a qualidade, a estabilidade e a consistência do projeto sem
criar processos desnecessários.

## 1. Processo de revisão

Toda Pull Request destinada à `main` deve ser analisada antes da integração.

A revisão deve considerar:

- Se a alteração atende ao objetivo proposto.
- Se respeita a arquitetura e os padrões da Hurtip.
- Se apresenta erros ou possíveis regressões.
- Se os testes necessários foram adicionados ou atualizados.
- Se a documentação precisa de alterações.

A profundidade da revisão deve ser proporcional à complexidade e ao risco da
contribuição.

### 1.1 Responsabilidades de revisão

As responsabilidades de revisão são distribuídas conforme os níveis
de governança da Hurtip:

- **Contributor:** pode apresentar observações, sugestões e feedback técnico.
- **Reviewer:** realiza avaliações técnicas das contribuições.
- **Senior Reviewer:** realiza revisões aprofundadas e avalia impactos
  arquiteturais.
- **Junior Maintainer:** revisa código, testes, documentação e funcionalidades.
- **Senior Maintainer:** realiza revisões avançadas, avalia riscos técnicos
  e orienta outros colaboradores.
- **Founder / Lead Maintainer:** coordena decisões finais e a integração
  de alterações na branch principal.

A profundidade da revisão deve considerar a complexidade da contribuição
e o conhecimento técnico necessário para avaliá-la.

### 1.2 Independência da revisão

O autor de uma contribuição não pode substituir a revisão independente
pela aprovação do próprio trabalho.

As contribuições da liderança e dos mantenedores também estão sujeitas
aos requisitos obrigatórios de revisão e validação.

## 2. Resultados da revisão

Uma revisão pode resultar em:

- **Approved:** a alteração foi considerada tecnicamente adequada.
- **Changes requested:** existem problemas que precisam ser corrigidos.
- **Commented:** foram registrados comentários ou sugestões sem uma decisão
  formal de aprovação ou solicitação de alterações.

Uma aprovação técnica não garante a integração na `main`.

A validade de uma aprovação para fins de proteção da branch depende
das permissões efetivas do revisor e das regras configuradas no GitHub.

Comentários e recomendações técnicas não substituem as aprovações
obrigatórias exigidas pelas regras de proteção.

A integração na `main` permanece sob responsabilidade exclusiva do
Founder / Lead Maintainer, respeitando as verificações obrigatórias.

## 3. Critérios de aprovação

Uma contribuição pode ser aprovada quando:

- Atende ao objetivo proposto.
- Não apresenta problemas conhecidos que comprometam o funcionamento.
- Respeita a arquitetura e as convenções do projeto.
- Possui testes adequados à alteração.
- Não introduz regressões conhecidas.
- Atualiza a documentação quando necessário.

Problemas identificados devem ser explicados com clareza, indicando o que
precisa ser corrigido e, quando possível, o comportamento esperado.

Sugestões opcionais devem ser diferenciadas de problemas que impedem a
aprovação.

## 4. Alterações importantes

Mudanças em componentes centrais da Hurtip exigem atenção adicional,
especialmente em:

- Lexer e Parser.
- AST e Interpreter.
- Sistema de tipos e conversões numéricas.
- Bibliotecas e sistema de módulos.
- Tratamento de erros.
- Compilação e testes.

A revisão deve avaliar possíveis impactos na arquitetura, compatibilidade,
estabilidade e funcionamento da linguagem.

Quando necessário, uma alteração poderá receber avaliações técnicas adicionais.

### 4.1 Alterações relacionadas à segurança

Alterações que possam afetar a segurança ou a integridade do projeto
devem receber atenção adicional, especialmente em:

- Workflows do GitHub Actions.
- Scripts de compilação e automação.
- Dependências internas e externas.
- Configurações de permissões e acessos.
- Arquivos relacionados à responsabilidade pelo código (`CODEOWNERS`).
- Ferramentas e regras de análise de segurança.
- Infraestrutura de publicação de versões.
- Operações de rede e sistema de arquivos.
- Manipulação de credenciais, tokens e informações sensíveis.

A revisão deve considerar a finalidade, a necessidade e os possíveis
impactos de segurança das alterações.

Resultados de ferramentas automatizadas devem ser avaliados em conjunto
com a revisão humana.

Nenhuma ferramenta automatizada garante a identificação de todas
as vulnerabilidades ou alterações maliciosas.

## 5. Testes e integridade

Sempre que aplicável, as contribuições devem passar por:

- Configuração do CMake.
- Compilação do projeto.
- Execução dos testes automatizados.
- Verificação de possíveis regressões.

Os testes não substituem a revisão humana, e a revisão não substitui os testes.

Alterações relevantes realizadas após uma aprovação devem ser analisadas
novamente.

As verificações obrigatórias configuradas no repositório devem ser
concluídas com sucesso antes da integração.

As aprovações invalidadas por novas alterações devem ser obtidas novamente,
conforme as regras de proteção da branch.

As conversas de revisão devem ser resolvidas antes da integração.

Nenhum colaborador ou mantenedor deve contornar os mecanismos
obrigatórios de revisão, testes ou segurança.

Nenhuma contribuição deve ser aprovada sem análise adequada ou ter problemas
conhecidos ignorados apenas para acelerar sua integração.

## 6. Divergências técnicas

Divergências devem ser discutidas com base em argumentos técnicos e evidências.

Quando não houver consenso, poderá ser solicitada uma avaliação adicional.

Problemas que afetem a arquitetura, a estabilidade ou o funcionamento da
linguagem devem ser resolvidos antes da integração.

As decisões de autoridade e os limites de responsabilidade seguem o estabelecido
em `GOVERNANCE.md`.

## 7. Documentos relacionados

- [GOVERNANCE.md](../../GOVERNANCE.md) — estrutura de governança, cargos,
  responsabilidades e autoridade da Hurtip.
- [ROLE-PROGRESSION.md](ROLE-PROGRESSION.md) — critérios de progressão e
  requisitos dos níveis de colaboração.

- [MAINTAINERS.md](../../MAINTAINERS.md) — estrutura de manutenção,
  responsabilidades e permissões dos mantenedores.
- [SECURITY.md](../../SECURITY.md) — política de segurança e comunicação
  responsável de vulnerabilidades.

Esta política deve ser interpretada em conjunto com os documentos de governança
da Hurtip.

## 8. Atualizações

Esta política pode ser atualizada conforme a evolução da Hurtip.

As alterações devem ser propostas por Pull Request e avaliadas conforme as
regras de governança do projeto.

A versão vigente deste documento é a referência oficial para as revisões de
código da Hurtip.
