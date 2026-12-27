<?xml version="1.0" encoding="utf-8"?>
<!DOCTYPE TS>
<TS version="2.1" language="pt_BR">
<context>
    <name>AboutDialog</name>
    <message>
        <location filename="../qml/AboutDialog.qml" line="+12"/>
        <source>About Logs</source>
        <translation>Sobre o Logs</translation>
    </message>
    <message>
        <location line="+26"/>
        <source>Logs</source>
        <translation>Logs</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Inspect FreeBSD system, kernel, and Freesbee desktop logs.</source>
        <translation>Inspecione logs do sistema FreeBSD, kernel e sessão do desktop Freesbee.</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Copyright</source>
        <translation>Copyright</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>© 2026 Adjamilton Junior</source>
        <translation>© 2026 Adjamilton Junior</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>License</source>
        <translation>Licença</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>BSD-2-Clause</source>
        <translation>BSD-2-Clause</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Built with</source>
        <translation>Feito com</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>GitHub</source>
        <translation>GitHub</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Close</source>
        <translation>Fechar</translation>
    </message>
</context>
<context>
    <name>DemoBackend</name>
    <message>
        <location filename="../src/backend/demo_backend.cpp" line="+33"/>
        <source>FreeBSD sets /var/log/auth.log and /var/log/security to 0600 (root only) by default. Logs never elevates privileges. You can open any readable .log file via File → Open Log File…</source>
        <translation>O FreeBSD deixa /var/log/auth.log e /var/log/security como 0600 (só o root lê) por padrão. O Logs nunca pede privilégios de root. Você pode abrir qualquer arquivo .log que consiga ler em Arquivo → Abrir arquivo de log…</translation>
    </message>
</context>
<context>
    <name>FreeBsdBackend</name>
    <message>
        <location filename="../src/backend/freebsd_backend.cpp" line="+74"/>
        <source>Permission required to read /var/log/messages.</source>
        <translation>É preciso permissão para ler /var/log/messages.</translation>
    </message>
    <message>
        <location line="+61"/>
        <source>FreeBSD sets /var/log/auth.log and /var/log/security to 0600 (root only) by default. Logs never elevates privileges. You can open any readable .log file via File → Open Log File…</source>
        <translation>O FreeBSD deixa /var/log/auth.log e /var/log/security como 0600 (só o root lê) por padrão. O Logs nunca pede privilégios de root. Você pode abrir qualquer arquivo .log que consiga ler em Arquivo → Abrir arquivo de log…</translation>
    </message>
    <message>
        <location line="+5"/>
        <location line="+24"/>
        <source>%1 is readable only by root, so its lines are not shown.</source>
        <translation>Só o root pode ler %1, então as linhas dele não aparecem.</translation>
    </message>
    <message>
        <location line="-2"/>
        <source>Permission required to read /var/log/daemon.log or /var/log/cron.</source>
        <translation>É preciso permissão para ler /var/log/daemon.log ou /var/log/cron.</translation>
    </message>
</context>
<context>
    <name>LinuxBackend</name>
    <message>
        <location filename="../src/backend/linux_backend.cpp" line="+24"/>
        <source>Permission required to read %1. Run freesbee-logs --demo to preview FreeBSD logs.</source>
        <translation>Permissão necessária para ler %1. Execute freesbee-logs --demo para visualizar logs do FreeBSD.</translation>
    </message>
</context>
<context>
    <name>LogsController</name>
    <message>
        <location filename="../src/logs_controller.cpp" line="+96"/>
        <source>Important</source>
        <translation>Importantes</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>System (/var/log/messages)</source>
        <translation>Sistema (/var/log/messages)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Kernel (dmesg)</source>
        <translation>Kernel (dmesg)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Desktop (Freesbee)</source>
        <translation>Desktop (Freesbee)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Security &amp; Auth</source>
        <translation>Segurança e Auth</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Services &amp; Cron</source>
        <translation>Serviços e Cron</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Opened File</source>
        <translation>Arquivo aberto</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Logs</source>
        <translation>Logs</translation>
    </message>
    <message>
        <location line="+112"/>
        <source>Copied log entry to clipboard.</source>
        <translation>Entrada copiada para a área de transferência.</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Cannot export to this path.</source>
        <translation>Não é possível exportar para este caminho.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Could not write export file.</source>
        <translation>Não foi possível gravar o arquivo exportado.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Could not save export file.</source>
        <translation>Não foi possível salvar o arquivo exportado.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Exported %1 entries to %2.</source>
        <translation>%1 entradas exportadas para %2.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Only local log files can be opened.</source>
        <translation>Somente arquivos de log locais podem ser abertos.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Cannot read file: %1</source>
        <translation>Não foi possível ler o arquivo: %1</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Permission denied: %1</source>
        <translation>Permissão negada: %1</translation>
    </message>
    <message>
        <location line="+36"/>
        <location line="+1"/>
        <source>INFO</source>
        <translation>INFO</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>ERR</source>
        <translation>ERRO</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>ERROR</source>
        <translation>ERRO</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>WARN</source>
        <translation>AVISO</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>WARNING</source>
        <translation>AVISO</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Source: %1  ·  Service: %2  ·  %3</source>
        <translation>Fonte: %1  ·  Serviço: %2  ·  %3</translation>
    </message>
</context>
<context>
    <name>LogsView</name>
    <message>
        <location filename="../qml/LogsView.qml" line="+38"/>
        <source>File</source>
        <translation>Arquivo</translation>
    </message>
    <message>
        <location line="+3"/>
        <location line="+463"/>
        <source>Open Log File…</source>
        <translation>Abrir arquivo de log…</translation>
    </message>
    <message>
        <location line="-461"/>
        <location line="+85"/>
        <location line="+380"/>
        <source>Open Log File</source>
        <translation>Abrir arquivo de log</translation>
    </message>
    <message>
        <location line="-462"/>
        <source>Export Filtered…</source>
        <translation>Exportar filtrados…</translation>
    </message>
    <message>
        <location line="+3"/>
        <location line="+84"/>
        <location line="+314"/>
        <source>Export Filtered Logs</source>
        <translation>Exportar logs filtrados</translation>
    </message>
    <message>
        <location line="-394"/>
        <location line="+398"/>
        <source>Refresh</source>
        <translation>Atualizar</translation>
    </message>
    <message>
        <location line="-392"/>
        <source>Quit</source>
        <translation>Sair</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>View</source>
        <translation>Exibir</translation>
    </message>
    <message>
        <location line="+3"/>
        <location line="+90"/>
        <source>Important</source>
        <translation>Importantes</translation>
    </message>
    <message>
        <location line="-85"/>
        <location line="+86"/>
        <source>System</source>
        <translation>Sistema</translation>
    </message>
    <message>
        <location line="-81"/>
        <location line="+82"/>
        <source>Kernel</source>
        <translation>Kernel</translation>
    </message>
    <message>
        <location line="-77"/>
        <location line="+78"/>
        <source>Desktop</source>
        <translation>Desktop</translation>
    </message>
    <message>
        <location line="-73"/>
        <location line="+74"/>
        <source>Security &amp; Auth</source>
        <translation>Segurança e Auth</translation>
    </message>
    <message>
        <location line="-69"/>
        <location line="+70"/>
        <source>Services</source>
        <translation>Serviços</translation>
    </message>
    <message>
        <location line="-64"/>
        <source>Stop Live Mode</source>
        <translation>Parar modo ao vivo</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Start Live Mode</source>
        <translation>Iniciar modo ao vivo</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Light Mode</source>
        <translation>Modo claro</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Dark Mode</source>
        <translation>Modo escuro</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Help</source>
        <translation>Ajuda</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>About Logs</source>
        <translation>Sobre o Logs</translation>
    </message>
    <message>
        <location line="+236"/>
        <source>Live refresh active (2s)</source>
        <translation>Atualização ao vivo (2s)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>%1 sources readable</source>
        <translation>%1 fontes legíveis</translation>
    </message>
    <message>
        <location line="+59"/>
        <source>Dismiss</source>
        <translation>Fechar</translation>
    </message>
    <message>
        <location line="+25"/>
        <source>Live</source>
        <translation>Ao vivo</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Export</source>
        <translation>Exportar</translation>
    </message>
    <message>
        <location line="+42"/>
        <source>Permission Required for %1</source>
        <translation>Permissão necessária para %1</translation>
    </message>
    <message>
        <location line="+95"/>
        <source>Search messages, service, or PID…</source>
        <translation>Buscar mensagens, serviço ou PID…</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>All</source>
        <translation>Todos</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Errors %1</source>
        <translation>Erros %1</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Errors</source>
        <translation>Erros</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Warnings %1</source>
        <translation>Avisos %1</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Warnings</source>
        <translation>Avisos</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Info</source>
        <translation>Info</translation>
    </message>
    <message>
        <location line="+190"/>
        <source>No log entries match the current filter.</source>
        <translation>Nenhuma entrada corresponde ao filtro atual.</translation>
    </message>
    <message>
        <location line="+32"/>
        <source>Entry Details</source>
        <translation>Detalhes da entrada</translation>
    </message>
    <message>
        <location line="+35"/>
        <source>Copy Entry</source>
        <translation>Copiar entrada</translation>
    </message>
    <message>
        <location line="+70"/>
        <source>Drop a log file to inspect</source>
        <translation>Solte um arquivo de log para inspecionar</translation>
    </message>
</context>
<context>
    <name>Main</name>
    <message>
        <location filename="../qml/Main.qml" line="+16"/>
        <location line="+1"/>
        <source>Logs</source>
        <translation>Logs</translation>
    </message>
</context>
<context>
    <name>main</name>
    <message>
        <location filename="../src/main.cpp" line="+50"/>
        <source>Logs</source>
        <translation>Logs</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Inspect FreeBSD system, kernel, and Freesbee desktop logs.</source>
        <translation>Inspecione logs do sistema FreeBSD, kernel e sessão do desktop Freesbee.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Run with deterministic sample FreeBSD + Freesbee logs.</source>
        <translation>Executar com logs de exemplo determinísticos de FreeBSD + Freesbee.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Run sample logs with /var/log/auth.log permission restricted (0600).</source>
        <translation>Executar logs de exemplo com /var/log/auth.log restrito (0600).</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Start in dark mode.</source>
        <translation>Iniciar no modo escuro.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Initial category: important, system, kernel, desktop, auth, or services.</source>
        <translation>Categoria inicial: important, system, kernel, desktop, auth ou services.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Optional local log file to inspect.</source>
        <translation>Arquivo de log local opcional para inspecionar.</translation>
    </message>
</context>
</TS>
