# Como escrevemos em português

The English edition is the source of facts, structure, and order (`../book/STYLE.md` applies here too). This page is about the voice in Brazilian Portuguese.

## A voz

Imagine alguém que entende do assunto, sentado ao seu lado na bancada, com um café na mão. Fala com "você", ri dos próprios erros e nunca faz você se sentir burro.

- Reescreva, não traduza. Leia o parágrafo em inglês, feche os olhos e conte aquilo para um amigo. Se a frase denuncia o inglês, comece de novo.
- Português do Brasil, falado mas correto: "a gente" e "nós" podem conviver, "pra" só dentro das conversas entre as peças. Sem gíria regional ou que envelhece rápido.
- Nada de tom de manual ("Neste capítulo, veremos...") nem de propaganda ("Incrível!").
- Evite gerundismo, voz passiva e fileiras de "seu/sua". Português usa menos possessivos e menos pronomes que o inglês.
- Uma piada que não funciona em português vira outra piada, ou nada. O fato fica.
- Não atribua gênero a quem lê: "Tudo pronto?", e não "Está pronto?".
- Sem travessão. Títulos com maiúscula só no início.
- Unidades e números à brasileira no texto: 3,3 V, 2.000 vezes. No código, e nos valores que o leitor vê na tela, fica como o programa mostra.

| Tradução | Gente falando |
|---|---|
| "Você pode estar se perguntando sobre os bits" | "E aqueles bits ali, servem pra quê?" |
| "Isso é realmente tudo o que PWM é" | "PWM é só isso" |
| "Tenha uma brincadeira com a figura" | "Mexa na figura à vontade" |
| "Faz sentido?" depois de cada parágrafo | Só quando a dúvida é real |

Do primeiro leitor brasileiro desta edição:

- Diga o que um programador diz. Um arquivo *inclui* outro, não "pede" outro.
- Um imperativo só: "aperte, solte, pegue, olhe". "Aperta, solta" é das conversas entre as peças.
- "O seu" pode ser de quem lê ou da peça. Na dúvida, dê o nome da coisa: "ficar com o resistor".
- Mantenha gênero e número do começo ao fim da passagem, e não troque "a gente" por "nós" no meio da frase.
- "Não sabe mais", e não "já não sabe". "Já vem com", e não "vem logo com".
- Pergunta sem verbo do inglês ganha o verbo de volta: "Ou se for numa fábrica?"
- Capítulo é um lugar: "igual ao que a gente fez no @sec-x", não "igual ao @sec-x".
- Mesmo quando a peça ganha um apelido carinhoso, o nome que se procura na internet aparece uma vez, em itálico.
- O que quem lê escreve no próprio programa pode estar em português ("liga", "desliga").

## Natural, e não traduzido

Escreva a frase como um técnico brasileiro a diria, sem seguir a estrutura do inglês. A conversa continua, só que em português de verdade.

- Use o termo técnico consagrado: "tolerância de 5%", "no pior caso", "garantido pelo datasheet".
- Para aproximar um número, "cerca de" ou "mais ou menos", e não "uns" ou "umas".
- Preserve o sentido técnico. Garantido, típico, recomendado e máximo são coisas diferentes.
- Diga a referência: "dentro da faixa de 1,83 V a 3,6 V", e não "bem no meio", quando o texto não disse no meio de quê.
- No fim, releia só o português, sem o inglês ao lado. Se soar traduzido, reescreva a frase inteira.

| Soa traduzido | Natural |
|---|---|
| "resistores 5% errados para o pior lado" | "com resistores de 5% de tolerância, no pior caso" |
| "lê 1 com certeza a partir de uns 1,83 V" | "só tem garantia de ser lido como 1 a partir de cerca de 1,83 V" |
| "O filtro agora é seu. Ele acerta todas as mensagens que o pessoal rotulou, e nas novas daria na mesma jogar uma moeda." | "O filtro agora é seu, ele acerta todas as mensagens que o pessoal rotulou, mas para as mensagens novas ainda é o mesmo que jogar uma moeda." |

Um pensamento, uma frase: junte com vírgula, "e", "mas", "porque", "então" o que a gente fala de uma vez. O contraste leva "mas". Use a ordem da fala, sem inverter para dar efeito. Fica curta só a frase que é a piada, a virada ou o aviso.

## Da metáfora para o nome real

Regra geral: a metáfora apresenta o conceito novo. Depois de explicado, use sempre o nome real, também nos capítulos seguintes: interrupção, e não campainha; bit-banding, e não portinha; struct, e não ficha; arquivo, e não gaveta. Os apelidos da tabela abaixo valem só para a primeira explicação.

## O termo ao lado do que ele nomeia

O termo técnico vai entre parênteses, junto da explicação: "de nível baixo para alto (borda de subida, ou *rising*) e de alto para baixo (borda de descida, ou *falling*)". Não deixe para uma frase depois ("A ST chama de..."). Em seguida, diga o que fazer com ele. A frase separada só vale quando o nome é a surpresa ou a piada.

## Diga o que acontece de verdade

Descreva o circuito pelo que dá para medir: "quando pressionado, o KEY_UP eleva a tensão do pino para 3,3 V", e não "o KEY_UP traz 3,3 V" nem "o botão traz o terra". Se o texto faz uma pergunta, a resposta vem logo em seguida e com o nome certo ("então é a borda de subida").

## O que não muda

- Código, nomes de arquivos, de pinos, de registradores, comandos, o que o programa imprime. Os programas são os mesmos nas duas edições, e foram testados assim. Quando o texto cita algo em inglês que aparece na tela, explique o sentido na primeira vez.
- Comentários em blocos de código escritos dentro do capítulo são traduzidos. Os dos programas incluídos ficam em inglês.
- Links, referências `@sec-` e `@fig-`, `manual="..."`, includes, a ordem das seções e dos blocos. `check_translation.py` compara tudo isso.
- Os títulos fixos levam a âncora em inglês:

| Inglês | Português |
|---|---|
| Before you go on, take a guess | `## Antes de seguir, dê um palpite {#before-you-go-on-take-a-guess}` |
| Before you run it, take a guess | `## Antes de rodar, dê um palpite {#before-you-run-it-take-a-guess}` |
| Can you spot the bug? | `## Achou o bug? {#can-you-spot-the-bug}` |
| Your turn | `## Agora é com você {#your-turn}` |
| What we changed from the original | `## O que mudamos do original {#what-we-changed-from-the-original .unnumbered}` |
| Show me (callout) | `## Mostra aí` |
| Check your answer (callout) | `## Confira` |
| We couldn't try all of this | `## Não deu para testar tudo` |

## Palavras

Use o que se fala em bancadas e cursos no Brasil. Se uma busca em português pelo termo traduzido não acha nada, fica o termo em inglês. O nome em inglês aparece uma vez, em itálico, quando ajuda a procurar na internet.

| Inglês | Aqui | Não |
|---|---|---|
| board | placa | tabuleiro |
| chip, microcontroller | chip, microcontrolador | |
| pin | pino | |
| register | registrador | registro, registo |
| timer | timer | cronômetro (só na comparação) |
| exception; fault | exceção (*exception*); falha (*fault*) | acidente |
| interrupt, the bell | interrupção (a campainha só na apresentação) | |
| clock | clock | relógio (só para data e hora, ou na comparação) |
| duty cycle | duty cycle (ciclo de trabalho, na primeira vez) | |
| high, low (pin) | nível alto, nível baixo; "em 1", "em 0" | |
| input, output | entrada, saída | |
| pull-up, pull-down, push-pull, open-drain | iguais | |
| button, key | botão | chave |
| cap, jumper cap | jumper, "a pecinha do jumper" | boné, tampa |
| wire, cable | fio, cabo | |
| header (pins) | barra de pinos | cabeçalho |
| header file | arquivo `.h` | |
| struct, array, string | struct, vetor (*array*), texto (*string*) | |
| library | biblioteca | livraria |
| to flash, load a program | gravar | flashear, piscar |
| to run | rodar | correr |
| build, compile | compilar | construir |
| flag | flag | bandeira (só na comparação) |
| buffer, waiting room | buffer (sala de espera só na apresentação) | |
| rising / falling edge | borda de subida / de descida | |
| serial port, serial window | porta serial, janela serial | |
| debugger, debug | debugger, debugar | depurador, depuração |
| file, folder | arquivo, pasta | ficheiro |
| screen, touch screen | tela, tela de toque | ecrã |
| SD card | cartão SD | |
| noise | ruído | barulho |
| receiver, sender | receptor, quem manda | |
| twisted pair | par trançado | |
| network socket | entrada de rede | |
| adapter | adaptador | |
| temperature / light sensor | sensor de temperatura / de luz | |
| watchdog; feed the watchdog | watchdog; alimentar o watchdog (o cachorro só na apresentação) | |
| low-power, standby | baixo consumo, standby | |
| remap | remapear, remapeamento | |
| chapter, section | capítulo, seção | |
| handler | handler (*interrupt handler* na primeira vez) | tratador |
| main loop | loop principal | laço |
| note (a flag's) | recado | |
| clock cycle; tick (SysTick) | ciclo de clock; tick | |
| knob | botão giratório | |
| pad (touch) | área de toque | |
| input capture | captura de entrada (*input capture*) | |
| step (ADC) | degrau | |
| bus | barramento | |
| bootloader, linker | iguais | |
| stack, heap | pilha, heap | |
| offset | offset (deslocamento, na primeira vez) | |
| crystal | cristal | |
| form (init struct) | struct (ficha só na apresentação) | |
| drawer, menu, kitchen | arquivo ou seção, arquivo `.h`, arquivo `.c` (gaveta, cardápio e cozinha só na apresentação) | |
| bit-band door | bit-banding (portinha só na apresentação) | |
| EXTI line | linha (*Line* no código) | |
| bounce, debounce | bounce, debounce | quique, repique |
| alternate function | função alternativa | |
| delay | delay | espera (só o verbo, ou no sentido comum) |
| loop | loop | laço |
| slot (SD card) | encaixe | |
| sheet, sector (flash) | folha, setor | |
| datasheet | datasheet | folha de dados |
| checksum | checksum | conferência |
| memory leak | vazamento de memória | |
| tile (JPEG) | ladrilho | |

Os três vegetais não mudam de nome: romanesco, brócolis, couve-flor.

## The Portuguese edition, technically

- `../book/tools/localize.py` builds the diagrams, styles, filters, and `registers.yml` here from the English ones, with the dictionary in `strings/diagrams.json`. Never edit the copies.
- A key is `place|text`. `null` means that the text is code, or something the board really prints, and stays as it is. Visible words that are also names in the code are written `visible('word')` in `scripts.html`, and their place starts with `visible:`.
- `make check` stops when a text has no translation, when nothing uses a translation any more, or when a chapter's skeleton differs from the English one.
- Change the English edition first, then this one.
