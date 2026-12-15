# Parrot0 e le capacità di frontiera

> **Bilancio al 14 dicembre 2026, dopo il capitolo 78.** Sintesi del
> [programma di ricerca](../../TODO_TEORY.md), dei risultati del
> dossier e delle letture statiche fino a `56848290`. I riscontri in
> esecuzione citati qui sono quelli già documentati nel progetto.
>
> **Integrazione del 15 dicembre 2026.** Il
> [79](2026-12-14-il-motore-della-volonta-interiore.md) e
> l'[80](2026-12-15-come-avanza-la-frontiera.md) precisano la
> domanda della seconda fase. L'[81](2026-12-15-che-cosa-salvare-di-un-tentativo.md)
> ricava una mossa e un'obiezione in un campo finito. La fase resta aperta.

## Il verdetto

**Abbiamo una via costruttiva per alcune capacità. La sufficienza
dell'architettura per l'insieme delle capacità di un LLM di frontiera
è ancora una congettura.** Siamo lontani da poter dichiarare la
comparabilità. Quanto lontani in termini di tempo, dati o prestazioni
rimane da misurare.

Si possono separare tre domande.

| Domanda | Quanto possiamo sostenere |
|---|---|
| Parrot0 può ricavare qualcosa che il maestro non gli ha detto esplicitamente? | Sì, in famiglie circoscritte. Può per esempio dedurre quale limite basta per decidere e quale informazione resta da chiedere. |
| Può formare da sé il passaggio decisivo davanti a un problema di struttura nuova? | Il modello del [72](2026-12-14-il-generatore-delle-mosse.md) può enumerare una famiglia di strutture assenti dalla posizione iniziale. Resta da spiegare come la ricerca riconosca la soluzione utile fra le rivali, con prove accessibili e a un costo sostenibile. |
| Questo processo può sostenere dialogo, ragionamento e scrittura di qualità comparabile, a costi praticabili? | Questione aperta. Mancano sia la dimostrazione di scalabilità sia il confronto controllato per capacità. |

Per la [scommessa del progetto](../../PRINCIPLES.md) ci sono due
traguardi indipendenti. Il primo è la qualità delle risposte su usi
dichiarati. Il secondo è che, davanti a problemi nuovi, la conoscenza
accumulata riduca l'assistenza necessaria per imparare ancora.
Si può ottenere un ottimo risultato nel primo con molte regole
preparate apposta. Si può anche imparare in autonomia restando deboli
nel dialogo. Per il progetto servono entrambi.

## Che cosa abbiamo acquisito

**1. Un criterio per sapere quando basta.** Una prova valida può
bastare per dare un esempio. Per dichiarare un elenco completo occorre
rendere conto delle alternative. Se cambia una premessa, alcune
conclusioni perdono il sostegno, altre soltanto l'unicità o la
giustificazione precedente. I [capitoli 59](2026-12-13-dal-ragionamento-alla-kb.md)
e [60](2026-12-13-quando-basta-una-parte.md) danno risultati per
problemi finiti e condizioni esplicite. Il passaggio alla KB aperta,
con assenze e negazione per fallimento, rimane da giustificare.

Un precedente nel motore rende concreta la differenza. L'arrivo è alle
10, il trasferimento dura almeno zero. Si è pronti alle 10 o più tardi.
Per «almeno le 9» basta già. Per «entro le 9» basta a escluderlo.
Per «entro le 11» serve sapere se il trasferimento supera un'ora.
Il [resoconto E2a](../plans/interlocutore-di-frontiera.md#L1411)
documenta la distinzione. La relazione fra limiti e requisiti è stata
fornita dall'autore. Il valore della soglia dipende dal problema.

**2. Un modo di cercare il prossimo passo.** Dai possibili seguiti
si può ricavare quale proprietà debba avere un'azione intermedia.
Dagli effetti delle operazioni si può ricavare che cosa contare.
I [capitoli 61](2026-12-13-formare-il-prossimo-passo.md) e
[62](2026-12-13-scoprire-che-cosa-contare.md) mostrano come farlo in
modelli finiti. Resta costoso generare i seguiti e resta decisivo
chi ha scelto le operazioni disponibili.

**3. Un criterio per imparare a imparare.** Se due metodi spiegano
tutti i casi passati, serve un caso in cui prevedano esiti diversi
e un giudizio che non dipenda dal metodo sotto esame. Le correzioni
possono anche suggerire una relazione finora trascurata. I
[capitoli 63](2026-12-13-ricordare-per-correggersi.md),
[64](2026-12-13-scegliere-come-imparare.md),
[65](2026-12-13-la-dimensione-che-mancava.md) e
[66](2026-12-13-la-fila.md) precisano le condizioni e le scelte ancora
dell'autore. Il [resoconto E4](../plans/interlocutore-di-frontiera.md#L1728)
documenta un precedente che cambia la cautela su un altro caso.
La forma comune è predisposta e il risparmio di lavoro resta da misurare.

**4. Un controllo della comprensione indipendente dalla scorrevolezza
della risposta.** Il [capitolo 67](2026-12-14-lo-stato-fermo.md)
propone di seguire quanto è stato letto, quanto resta aperto e quali
alternative reggono. È un requisito teorico. I tre capitoli successivi
mostrano perché serve.

| Turno | Che cosa può riuscire | Che cosa può andare perduto |
|---|---|---|
| [Due nomi](2026-12-14-due-nomi-una-risposta.md) | Riconoscere entrambi gli oggetti | Stabilire se si chiede la funzione di uno o di entrambi |
| [Due proprietà](2026-12-14-quale-fatto-risponde.md) | Recuperare un fatto vero sull'oggetto | Giustificare perché risponda alla domanda e attribuirlo alla fonte giusta |
| [La meridiana](2026-12-14-dove-si-perde-lo-gnomone.md) | Dire una delle parti e ottenere il punto | Accorgersi che la descrizione ne nomina un'altra |

Questi casi mettono alla prova la stessa capacità. **Il sistema deve
ricavare dalla richiesta che cosa manca alla propria risposta.**
È qui che comprensione, ragionamento e iniziativa si incontrano.

**5. Un modo di generare le mosse e le obiezioni.** Due usi di uno
stesso dato possono essere separati nella IR. La ricerca prova
collegamenti, raccoglie quelli costruiti in una relazione e può usare
la relazione in un'altra mossa. Il [capitolo 72](2026-12-14-il-generatore-delle-mosse.md)
dimostra l'enumerabilità di frammenti positivi finiti e connessi,
con forme di partenza delimitate ed esplorazione equa. Il
[73](2026-12-14-la-contromossa-dell-ignoto.md) applica la stessa
apertura a una prova riuscita e ricava i casi su cui quattro regole
compatibili con *and* dissentono. Giudicare quei casi richiede
sostegni indipendenti. Il [74](2026-12-14-quale-legame-verificare.md)
ricava quale legame verificare per primo quando una fonte può
giudicarne uno alla volta. Un vincolo sulla seconda verifica può
cambiare il valore della prima.

## La roadmap che stiamo seguendo

L'ordine è quello del [capitolo 27](2026-12-13-stop-and-go.md).
Il giudizio aggiorna la [sintesi del capitolo 41](2026-12-13-la-teoria-in-una-pagina.md)
alla luce dei capitoli 57–81. Le fasi indicano dipendenze fra risultati.
Alcuni pezzi delle fasi successive esistono già.

| Fase | Stato | Che cosa autorizza a passare oltre |
|---|---|---|
| 1. Scoprire il dubbio utile | Risultato teorico [per classi delimitate](2026-12-13-quale-esperienza-cercare.md) | Da due spiegazioni compatibili ricavare la differenza che cambia la decisione e una prova capace di distinguerle. Dichiarare chi ha fornito le alternative. |
| **2. Descrivere il ciclo completo** | **Qui siamo. Aperta anche sulla carta.** | Dalle parole alla memoria e alla revisione, ricavare a ogni posizione i passi possibili, il loro ordine e la scelta restituita dalla ricerca. |
| 3. Far compiere il ciclo a parrot0 | Percorsi locali documentati. Manca la dimostrazione integrata | Una conversazione riproducibile sulla KB completa in cui parrot0 trova il contrasto, cerca il dato, rivede una risposta e ne spiega il motivo. |
| 4. Migliorare il modo di imparare | Ipotesi e precedenti circoscritti | Su una famiglia di struttura diversa serve meno guida. Ritirare la lezione pertinente fa perdere il vantaggio specifico e preserva le prove indipendenti. |
| 5. Sostenere crescita e dialogo aperto | Vincoli da seguire fin dall'inizio | Prosa nuova, memoria a distanza, spiegazioni naturali e ricerca selettiva reggono insieme, con tempi e memoria dichiarati, anche mentre cresce la KB. |
| 6. Confrontare con la frontiera | [Disegno del confronto](2026-12-13-che-cosa-conta-come-paragonabile.md) disponibile | Su famiglie riservate, misurare gli scarti per abilità, errori gravi, costo e aiuto esterno rispetto a un riferimento datato e attrezzato in modo comparabile. |

## Che cosa chiudere adesso

**Ipotesi di F. per la fase 2.** Nella [ricerca profonda contro
l'ignoto](2026-12-14-ricerca-profonda.md) una mossa propone una
conclusione o una prova. L'ignoto replica con un controesempio o con
l'esito compatibile più difficile. La ricerca deve produrre una
strategia che regga alle repliche, conservando ciò che è rimasto
ignoto ma non cambia la decisione. Il §I dà un caso risolto a mano.
Il §III espone il rischio di potare proprio le mosse generative.

Il [capitolo 71](2026-12-14-il-confine-mobile.md) colloca la partita
nella IR borderless. La scelta emerge dalla ricerca su una lista
ordinata di passi. I §§V–VI distinguono le norme insegnabili che
giustificano una potatura dalle preferenze di ricerca che si potrebbero
imparare osservando LLM reali. Il §VI del 72 precisa a quali condizioni
le cinque proposte su *sump pump* sono ricostruibili dall'archivio.

**Dopo il [monito di F.](../../TODO_TEORY.md#monito-14-dicembre-2026-sera).**
Il [78](2026-12-14-quando-la-ricerca-impara.md) segue una stessa
ricerca fino al punto in cui cambia il modo di scegliere una prova.
La regola ricavata può servire anche a cercare una nuova osservazione
quando tutti i calcoli sui vecchi ingressi sono destinati a fallire.
È un risultato condizionale. Occorre ancora ricavare dal turno quale
seguito vada garantito e chi possa giudicarlo indipendentemente.

**Il circuito che cambia durante la ricerca.** Il
[79](2026-12-14-il-motore-della-volonta-interiore.md) collega l'iniziativa
a una conclusione ancora in uso. L'[80](2026-12-15-come-avanza-la-frontiera.md)
prende sul serio l'idea di F. che parte dell'ignoto si incontri
già nella IR, dove un tratto è ancora senza nome o ha pochi legami
utilizzabili. La KB può già rileggere due tentativi dopo averne
ricavato un indizio comune. Resta da spiegare come dai tentativi
stessi si ricavi **quale collegamento costruire** quando la forma
dell'intervento è nuova. Una prima mossa può mostrare il suo valore
soltanto attraverso l'uso che ne farà un'altra.

**Una prima costruzione.** Nell'[81](2026-12-15-che-cosa-salvare-di-un-tentativo.md)
un tentativo interrotto dà accesso a una premessa che un altro
ramo avrebbe saputo usare. Lo scambio espone un caso che lo
smentisce. Dei tre controlli trovati nelle clausole, uno solo
separa i casi. Il [conto sui sorgenti](2026-12-15-conti-del-81.md)
mostra il costo in soluzioni perse di una soglia troppo esigente.
Restano da ricavare gli impegni che autorizzano il confronto e da
prevedere quando cambiare il circuito convenga più che rifare la
strada già nota, a parità di lavoro.

**Un caso di sviluppo.** Sulla meridiana conosciamo già la risposta.
La parte interessante comincia quando
parrot0 ha trovato una risposta plausibile e nessuno lo ha corretto.

1. Dalla domanda ricavare se basta una parte o si chiede la descrizione.
2. Dalla prova della risposta individuare il tratto rimasto fuori.
3. Stabilire se quel tratto può modificare il ruolo richiesto. Dopo
   *a flat plate*, sia *and a gnomon* sia *in the museum* lasciano
   tre parole. Solo il primo finale aggiunge una parte. Chiedendo
   il luogo si inverte la rilevanza.
4. Tornare alla frase e aggiornare la conclusione conservando la fonte
   e il limite «nel senso più stretto». Se la lettura rimane incerta,
   dire con precisione che cosa manca.
5. Mostrare quale conclusione resta valida se una premessa viene
   ritirata. Stabilire quali operazioni e lezioni siano riutilizzabili
   in una famiglia ancora inedita.

**Dove siamo sul passo 3.** Il §V del 72 ricava due proiezioni diverse
per le due code. La domanda può lasciare aperto il posto dell'oggetto.
L'autore ha ancora risolto il pronome, fornito le letture nominali e
richiesto l'elenco completo. Il §IV del 73 mostra quanto costa
distinguere le rivali quando i giudizi sono disponibili. Resta da
ricavare quali prove li giustificano nel turno intero.

Il [74](2026-12-14-quale-legame-verificare.md) mostra che nel
[testo sull'erosione](../../tests/fixtures/prose/ladder/r420.txt)
persino attribuire al danno le strade e le case lascia aperta la
questione se il danno sia elencato fra gli effetti. Il §V prova
a formare i gruppi che entrano in quel conto. Sulla meridiana
recupera *a flat plate* ma anche *a gnomon,* con la virgola.
Il [75](2026-12-14-dove-finisce-il-gruppo.md) ricava quella
correzione come separazione di due estremi e la mette alla prova
su *12,952* e *25%*. Il [76](2026-12-14-di-chi-e-l-ultima-parola.md)
passa dalla finestra al legame. Sull'elenco *warm, shallow, clear,
sunny, and agitated water* due prove contate sul testo sostengono
due letture senza escludere le altre, e le classi dichiarate oggi
non ne sostengono nessuna.
Il [77](2026-12-14-altri-rispetto-a-chi.md) segue il posto aperto
di *other* e trova uno stato plurale che il testo non chiude.
Il §VI del 78 mostra che, a testo fermo, cambiando la richiesta o
la competenza della fonte cambia quale domanda può bastare.
Il [controllo del capitolo 57](2026-12-13-dove-la-differenza-non-ce.md)
mostra quanto facilmente il lettore possa supplire alla teoria.

## Quanto manca alla frontiera

Anche un successo su quell'episodio lascerebbe aperte tre questioni.

- **Rappresentazioni nuove.** Da dove arriva la somiglianza utile
  quando la lingua o il problema hanno una forma mai incontrata?
  Il [capitolo 39](2026-12-13-due-nuclei-a-confronto.md) distingue
  due rischi. Imparare troppo lentamente e imparare molto restando rigidi.
- **Scelta sotto vincoli.** Quante alternative si possono formare,
  controllare e riaprire in tempo utile? Una ricerca interrotta deve
  rimanere riconoscibile. Dare priorità a una via lascia aperte le altre.
- **Ampiezza e qualità.** Sapere comune, iniziativa, ragionamento che
  richiede un'idea, scrittura aperta e adattamento all'interlocutore
  richiedono riscontri propri. Anche i vantaggi attesi di parrot0 su
  memoria, provenienza e ritiro vanno misurati contro un riferimento
  dotato degli strumenti concordati.

Per questo una percentuale di completamento sarebbe arbitraria.
La misura più informativa nel prossimo tratto sarà **quanta guida
serve per la famiglia nuova, a parità di qualità**. Contano i problemi
chiusi correttamente senza suggerimenti, le richieste di chiarimento
utili, le omissioni, le conclusioni prive di prova e il costo. Se
migliorano solo i casi preparati, abbiamo esteso il repertorio. La
promessa di trasferimento resta ancora da verificare.
