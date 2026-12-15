# Rastreabilidade de IA

| Pedido ao agente | Aceito/rejeitado | Justificativa técnica e verificação |
|---|---|---|
| Etapa 01 (Claude Code): explicar o que a seção 8.3 do guia pede. | Aceito | Resumo conferido com o README, a tabela de contrato e `tests/contrato.py`/`tests/contrato.cpp`. |
| Etapa 01 (Claude Code): implementar o alerta de nível (`< 20`) e de temperatura (`> 45`) em `include/sensores.hpp` e `src/sensores.py`, e o painel em `src/painel.cpp` e `src/painel.py`. | Aceito | A regra fica em cada especialização. O painel consulta só `tag`, `valor()`, `unidade()` e `emAlerta()`/`em_alerta()`, sem `isinstance`, cast ou `switch` de tipo. Fronteiras exatas (20 e 45) não alertam, como a tabela pede. Verificado com `make test ETAPA=01` (C++ e Python OK) e `make run` (`LT-101: 15.0 % \| ALERTA`, `TT-201: 15.0 C \| OK`). |
| Etapa 02 (Claude Code): implementar atualização (`0..10`, só valores finitos) e alerta (`> 8`) da pressão em `include/sensores.hpp` e `src/sensores.py`, e completar `docs/diagrama.md`. | Aceito | Leitura inválida é rejeitada antes de alterar o estado, como em nível e temperatura; 8 exato não alerta. Painel não foi alterado (`git diff pratica/01-painel -- src/painel.cpp src/painel.py` vazio). Verificado com `make test ETAPA=02` (etapas 01 e 02 OK em C++ e Python) e `make run` (`PT-301: 8.5 bar \| ALERTA`). |
