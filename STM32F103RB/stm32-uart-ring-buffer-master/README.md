# Prova del ring buffer UART su NUCLEO-F103RB

Il progetto usa il codice generato da `stm32-uart-ring-buffer-master.ioc`. L'ingresso del firmware è `Core/Src/main.c`. In `Core/Src/stm32f1xx_it.c`, l'interrupt di USART2 chiama direttamente la libreria. La HAL e CMSIS sono già in `Drivers`.

CMake usa la libreria esterna in `C:/Repo/LSG-Microcontroller-Libraries/STM32/UART Ring Buffer`: compila `Src/UartRingbuffer.c` e cerca gli header in `Inc` prima degli include locali. Il percorso è configurabile tramite la variabile CMake `UART_RING_BUFFER_DIR`. Dopo una modifica dei percorsi, riconfigura CMake per aggiornare anche `build/Debug/compile_commands.json` e gli include dell'editor.

USART2 usa PA2 per trasmettere e PA3 per ricevere, a 115200 baud, 8 bit, nessuna parità, 1 bit di stop e nessun controllo di flusso. Il LED LD2 su PA5 lampeggia durante la prova. Il clock di sistema è a 16 MHz, ricavato dall'oscillatore interno HSI tramite PLL. Il debug Serial Wire è attivo su PA13 e PA14.

## Compilare e provare in Visual Studio Code

1. Apri la cartella `stm32-uart-ring-buffer-master` in Visual Studio Code. Il preset Windows usa `cmake`, `make.exe` e `arm-none-eabi-gcc` dal `PATH`.
2. Premi **Ctrl+Maiusc+B** per configurare e compilare in **Debug**. Il firmware è `build/Debug/UART_RING_BUFFER_STM32F103RB.elf`. CMake genera anche `build/Debug/compile_commands.json`, da cui l'editor legge gli stessi percorsi degli header e le stesse macro usati dal compilatore.
3. Con l'estensione STM32CubeIDE per Visual Studio Code e la sonda collegata, seleziona **STM32Cube: Debug via ST-LINK** e premi **F5** per caricare il firmware. Se il debugger si ferma in `main`, premi **Continua**.
4. Apri la porta seriale collegata a USART2 (per una Nucleo-64 con la configurazione di fabbrica, è la porta virtuale ST-LINK). Invia `hello42` in un'unica trasmissione per ricevere `received`. Se invii solo `hello` con il fine riga automatico disabilitato, la scheda risponde `not received` allo scadere dell'attesa per i due byte. La lettura avviene dopo il lampeggio, quindi la risposta può impiegare qualche secondo. [Manuale Nucleo-64, sezione 7.10](https://www.st.com/resource/en/user_manual/um1724-stm32-nucleo64-boards-mb1136-stmicroelectronics.pdf#page=26)

Per compilare in **Release**, apri **Terminale → Esegui attività…** e seleziona **STM32: Compila Release**. Il task configura CMake e genera `build/Release/UART_RING_BUFFER_STM32F103RB.elf` senza caricarlo sulla scheda.

Per compilare e caricare il firmware in **Release**, collega la scheda tramite ST-LINK e scegli **Terminale → Esegui attività… → STM32: Release - Build and Flash**. Se la compilazione riesce, STM32CubeProgrammer scrive il firmware via SWD, verifica la scrittura e riavvia il microcontrollore.

Dal terminale integrato puoi usare i comandi seguenti per Debug. Per Release sostituisci `Debug` con `Release` in entrambi i comandi.

```powershell
cmake --preset Debug
cmake --build --preset Debug
```

Per rigenerare il firmware, apri `stm32-uart-ring-buffer-master.ioc` in CubeMX. Lascia attivo **Keep User Code**. Per l'interrupt globale di USART2 tieni attivo **Generate IRQ Handler** e disattiva **Call HAL handler**, perché il blocco `USER CODE` chiama `Uart_isr()`. [Manuale STM32CubeMX, configurazione NVIC](https://dev.st.com/stm32cube-docs/stm32cubemx/6.19.0/en/docs/markup/CubeMX_UserManual/chapters/04_4_stm32cubemx_user_interface.html)

## Riutilizzare la libreria in un altro progetto STM32F103RB

1. Dalla libreria in `C:/Repo/LSG-Microcontroller-Libraries/STM32/UART Ring Buffer`, aggiungi `Src/UartRingbuffer.c` ai sorgenti compilati e `Inc` agli include. Il progetto deve già fornire STM32CubeF1, la macro `STM32F103xB` e la configurazione HAL della scheda. Se chiami la libreria da un file `.cpp`, compila `UartRingbuffer.c` come sorgente C.
2. Configura USART2 con interrupt e usa un'unica definizione di `UART_HandleTypeDef huart2`. Chiama `Ringbuf_init()` dopo `HAL_UART_Init()`.
3. Nel gestore `USART2_IRQHandler()` chiama `Uart_isr(&huart2)` al posto del gestore HAL per quella porta. Per i metodi con timeout serve il tick HAL standard.
4. Usa `Uart_read()` per estrarre un byte, `Uart_peek()` per leggerlo senza consumarlo e `Uart_write()` per accodare un byte in trasmissione. Ogni coda ha 64 posizioni, di cui 63 utilizzabili. Quando la coda RX è piena, il nuovo byte viene scartato.

