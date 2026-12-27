# Logs

O Logs inspeciona registros do sistema FreeBSD, kernel, serviços e sessão do desktop Freesbee sem precisar de privilégios de root.

## Categorias

- **Importantes (`Ctrl+1`):** reúne erros e avisos de todas as fontes legíveis.
- **Sistema (`Ctrl+2`):** `/var/log/messages` (`syslogd`).
- **Kernel (`Ctrl+3`):** `/sbin/dmesg` e `/var/run/dmesg.boot`.
- **Desktop (`Ctrl+4`):** o que a sessão atual do Freesbee escreveu: o labwc, o shell e os apps abertos por ele. O `freesbee-session` grava isso em `~/.local/state/freesbee/session.log` e guarda o da sessão anterior em `session.log.old`.
- **Segurança e Auth (`Ctrl+5`):** `/var/log/auth.log` e `/var/log/security` quando legíveis pelo seu usuário.
- **Serviços (`Ctrl+6`):** `/var/log/daemon.log` e `/var/log/cron`.

## Busca, Modo Live e Exportação

- Filtre por severidade (**Todos**, **Erros**, **Avisos**, **Info**) ou busque por mensagem, serviço ou PID (`Ctrl+F`).
- Ative **Ao vivo** para atualizar automaticamente a cada 2 segundos.
- Clique em qualquer entrada para ver a linha completa em **Detalhes da entrada** e copiá-la com **Copiar entrada**.
- Exporte a visualização filtrada com **Exportar** (`Ctrl+E`), ou abra qualquer arquivo `.log` local por **Arquivo → Abrir arquivo de log…** (`Ctrl+O`) ou arrastando para a janela.

## Atalhos de Teclado

| Atalho | Ação |
| --- | --- |
| `Ctrl+1`–`Ctrl+6` | Trocar categoria |
| `Ctrl+F` | Buscar nos logs |
| `Ctrl+O` | Abrir arquivo de log local |
| `Ctrl+E` | Exportar logs filtrados |
| `Ctrl+R` / `F5` | Atualizar |
| `F1` | Abrir Ajuda |
| `Ctrl+Q` | Sair |
