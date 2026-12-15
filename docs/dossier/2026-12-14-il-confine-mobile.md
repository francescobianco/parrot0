# 71. Il confine mobile

> **Proposta di F.** Lo spazio delle mosse della [ricerca profonda
> contro l'ignoto](2026-12-14-ricerca-profonda.md) è la **IR borderless**.
> Le celle logiche possono nascere senza nome. Quando entrano in relazione
> con il resto, il confine si sposta. Anche la potatura etica, morale e
> funzionale è oggetto di apprendimento e di ricerca ricorsiva. Per
> modellare la valutazione e il modo di indagare, osservare LLM reali.
>
> **Statuto.** Sviluppo teorico della proposta, lettura statica a
> `13d2d527` con il profilo completo `agi` e due trascrizioni d'archivio.
> Nessuna esecuzione o nuova interrogazione. Le varianti sono costruite qui.

## I. Come parlare di una cosa prima di sapere che cos'è

Sostituisco *gnomon* nella [meridiana del capitolo 70](2026-12-14-dove-si-perde-lo-gnomone.md)
con un nome di fantasia. «La meridiana è composta da una piastra e
da un naro». Posso rispondere alla domanda sulle parti citate nel
testo. Alla domanda «Che cosa fa il naro?» so già **di che cosa**
cercare la funzione. Quel progresso è avvenuto senza una definizione.

| Che cosa arriva | Che cosa posso riusare | Che cosa rimane al confine |
|---|---|---|
| Un tratto di frase ancora inspiegato | La sua posizione in quella fonte | Che rapporto ha con la frase? |
| Una lettura che lo coordina alla piastra | Un secondo elemento della descrizione, che posso chiamare «naro» | A cosa serve? È lo stesso oggetto citato altrove? |
| «Il naro proietta l'ombra», riferito allo stesso esemplare | Una funzione attribuita all'oggetto da quella fonte | Vale per tutti i nari? Come avviene? |

Il primo nome è un indirizzo. Permette a due ipotesi di parlare della
stessa occorrenza anche se una la legge come oggetto e l'altra come
parte di un nome composto. Un secondo passo dà un'identità a ciò di
cui parla il testo. Due occorrenze possono rimandare alla stessa cosa.
Una stessa grafia può rimandare a cose diverse. Se cade la prova della
coreferenza, la funzione resta nella seconda frase e perde il legame
con la prima. Entrambe le occorrenze sono ancora consultabili.

**Il confine passa anche dentro una singola entità.** È già nota come
parte ed è ancora ignota quanto alla funzione. Può mancare persino il
nome di una relazione. Allora si possono conservare le coppie di
occorrenze che richiedono una spiegazione comune, come nel
[capitolo 65](2026-12-13-la-dimensione-che-mancava.md). Dare un nome
alla relazione candidata permette di discuterla. Per usarla come
regola occorrerà ancora distinguerla dalle rivali su altri casi.

### La frontiera della IR

**Precisazione di F., 15 dicembre 2026.** Possiamo cercare l'ignoto
anche nella parte della IR ancora da battezzare o con pochi collegamenti
verso ciò che sappiamo usare. Combattere l'ignoto, in questo senso,
significa incorporare una parte della frontiera nella conoscenza e
raggiungere da lì un'altra frontiera.

Nell'esempio del *naro*, appena si riconosce una seconda parte si
può formulare una domanda sulla sua funzione. Se si stabilisce che
proietta l'ombra, diventa possibile cercare quali sue proprietà
determinino la posizione dell'ombra. Ogni passo cambia sia i legami
disponibili sia le domande che il circuito è in grado di formare.
La quantità di domande aperte può perfino aumentare.

La scarsità di collegamenti può riguardare un uso preciso di una
cosa altrimenti ben nota. Il [capitolo 80](2026-12-15-come-avanza-la-frontiera.md)
segue un collegamento fin dentro la prova che sta cambiando. Propone
di cercare regolarità in questi passaggi e di valutare una mossa
anche per ciò che consente di imparare alla prossima occasione.
È una possibile componente della valutazione. Rimane aperto quanto
della ricerca possa spiegare.

## II. Che cosa cambia nella partita

Per rendere esplorabile la IR propongo che una posizione comprenda la
domanda, la rete attuale, le fonti recuperabili, le scelte ancora
revocabili e le risorse. Una mossa può creare una cella, proporre un
legame, cercare una prova oppure separare due identità prima confuse.
Una variante della rete rimane ipotetica finché se ne valuta il sostegno.
Il confine di una prova è l'insieme dei punti in cui un legame ancora
incerto può cambiarne la conclusione o la giustificazione.

**Precisazione di F. La scelta è l'uscita della ricerca. A ogni
posizione si esplora una lista ordinata di passi possibili.** Un passo
può specificare insieme il punto della IR, l'operazione e i suoi
argomenti. Perciò è possibile considerare più punti e più operazioni
nella stessa lista. Ogni passo apre una posizione con la propria lista,
anche grazie alle nuove celle e ai nuovi legami appena introdotti.

L'ordine decide quale ramo visitare per primo. La ricerca confronta
i seguiti ammessi dalla potatura e riporta il loro valore alla
posizione di partenza. Nel [problema dei tre bit](2026-12-14-ricerca-profonda.md)
si può esplorare nell'ordine q, r, p. Con due letture disponibili
solo p garantisce la risposta contro ogni replica. Si può dunque
esaminare p per ultimo e sceglierlo per primo. Qui le due letture
limitano l'esecuzione del piano. Se si limita anche il tempo per
cercarlo, l'ordine può incidere sulla soluzione trovata.

Nella [prima formulazione](2026-12-14-ricerca-profonda.md) l'ignoto
sceglieva fra situazioni già descrivibili. Qui può accadere qualcosa
prima impossibile da esprimere. Un'unica lettura «oggetto incompleto»
si divide in «nome interrotto», «elenco interrotto» e magari altro.
Si può aver capito di più e avere **più alternative aperte**.

Propongo di distinguere due operazioni. **Articolare** introduce una
differenza e conserva il legame di ogni nuova lettura con quella da
cui proviene. **Discriminare** usa un'evidenza per escludere una lettura.
Se si cancella mentalmente la distinzione appena introdotta e si torna
alla descrizione precedente, si vede quale vecchia conclusione era
comune a tutti i casi e quale dipendeva dall'averli confusi.

Un esempio dalla [sonda sui riferimenti](../../tests/sym/reference-2026-08-31-minimax-m2.5.md#L30).
Il libro rosso è sul tavolo, il blu sulla mensola. A «Dove si trova il
libro?» il modello elenca entrambi e chiede quale si intenda. Ora
suppongo che tutti e due siano sul tavolo. La domanda ammette una
risposta unica anche se l'identità resta aperta.

**Piccolo risultato.** Assumo una posizione per libro, un insieme
non vuoto ed esaustivo di referenti e la richiesta di un luogo esatto.
Scegliere il referente è superfluo se e solo se tutti hanno la stessa
posizione. Se coincidono, quella risposta vale per ciascuno. Se due
differiscono, l'ignoto può smentire ogni risposta singola. Se emerge
un terzo libro pertinente, occorre verificare la premessa di copertura
e il suo luogo. Una regola che contasse solo le ambiguità chiederebbe
sempre un chiarimento nei due casi iniziali.

Questo dà un arresto locale per la ricerca. Ci si può fermare per la
domanda di oggi e conservare l'identità aperta per domani. Una vittoria
vale rispetto alle fonti, alle distinzioni e alle ipotesi di copertura
dichiarate. L'esaurimento del tempo lascia una ricerca incompleta.

## III. Una lista senza preselezionare il confine

Il [banco su *sump pump*](../../tests/p0t/language/l2_reading_choices.p0t#L12)
prevede che «A float switch controls the sump pump.» dia prima
`object(sump)`. Il maestro indica *pump*. Alla rilettura il banco esige
`object(sump_pump)` e il ritiro del primo legame. Da dove potrebbe
venire la candidatura di *pump* se il maestro tacesse?

Il [produttore](../../src/code.c#L147) conserva i token anche quando
`phrase_boundary_stop` chiude il candidato nominale prima di uno di
essi. Pubblica [intervallo e motivo](../../src/code.c#L258). Le
[regole di arresto](../../kb/core/input.p0#L195) dipendono dalla KB.
[*Pump* è anche un verbo](../../kb/core/english-grammar/verbs.p0#L1257).
La [presenza di un verbo precedente](../../kb/core/grammar.p0#L4877)
può bloccare quel motivo di chiusura. Procedo **sotto la condizione** che
la IR della frase conservi due ricevute nominali, *A float switch*
e *the sump*, e i token con le loro [adiacenze](../../src/code.c#L273).
Il solo fatto `object(sump)` non prova che le ricevute ci siano.

1. Enumerare le parole dello stesso ingresso con
   [`reading_word_token`](../../kb/core/reading-choices.p0#L77).
   Legare così la parola **prima** di chiederne l'unicità. Con la
   parola libera il `findall` raccoglierebbe i token dell'intera frase.
2. Per ogni parola legata lasciare **libero l'identificatore della
   ricevuta**. Cercare sia le [chiusure anticipate](../../kb/core/reading-choices.p0#L94)
   sia le [estensioni](../../kb/core/reading-choices.p0#L102).
   La prima relazione cerca una parola interna a un unico sintagma.
   La seconda cerca una parola che inizi uno spazio dopo la sua fine.
3. Per mostrare la lista uso un ordine riproducibile, per inizio e poi
   per fine del nuovo intervallo. È un ordine illustrativo. La priorità
   appresa del §VI potrebbe cambiarlo.

| Visita | Ricevuta trovata | Operazione proposta | Intervallo risultante, fine esclusa |
|---|---|---|---|
| 1 | *A float switch* | Chiudere prima di *float* | [0, 1) · *A* |
| 2 | *A float switch* | Chiudere prima di *switch* | [0, 7) · *A float* |
| 3 | *A float switch* | Estendere fino a *controls* | [0, 23) · *A float switch controls* |
| 4 | *the sump* | Chiudere prima di *sump* | [24, 27) · *the* |
| 5 | *the sump* | Estendere fino a *pump* | [24, 37) · *the sump pump* |

Per esempio *the sump* comincia a 24 e occupa 8 caratteri. Il token
che inizia a 24 + 8 + 1 = 33 è *pump*. Anche *controls* soddisfa il
medesimo vincolo per l'altra ricevuta. Le due chiusure che lasciano
solo un articolo mostrano quanto poco richieda una proposta geometrica.

**Risultato condizionale.** Con queste due ricevute la quinta mossa
entra nella lista senza che il maestro indichi la ricevuta, la parola
o quale delle due operazioni debba vincere. Ho fornito io le due
relazioni da enumerare e l'ordine di visita. Per stabilire il valore
di ciascun ramo occorre seguire gli effetti sulla lettura e sulla
risposta, confrontandoli anche con quelli di mantenere la lettura
attuale. La [revisione](../../kb/core/reading-choices.p0#L148) cambia
la memoria. La tabella mostra solo proposte e non dimostra che la
quinta vinca.

Il [capitolo 72, §VI](2026-12-14-il-generatore-delle-mosse.md#vi-lo-stesso-generatore-su-una-parola-rimasta-nellarchivio)
controlla la premessa sui token. Nel passaggio al turno archiviato la
superficie e la parola seguono vie diverse.

## IV. Dove si ferma la stessa costruzione sulla meridiana

Il [testo originale](../../src/brain/99-registry.c#L7480) consente di
tornare alla frase. Il [lettore](../../src/brain/10-memory-knowledge.c#L5895)
conosce durante il legame il conto sei su nove nelle condizioni del
capitolo 70. Il conto e l'intervallo della prova vanno distinti.
Se è rimasto solo il testo, occorre ricostruire la lettura che ha
sostenuto la risposta. La KB può anche [indicare una forma irrisolta](../../kb/core/input-structure.p0#L120)
senza conoscere il concetto corrispondente.

Consideriamo le due code dopo *a flat plate*. Anche trovando la prima
parola esclusa, la ricerca ha ancora da scegliere a che cosa legarla.

- In *and a gnomon* la [congiunzione](../../kb/core/input-structure.p0#L516)
  suggerisce una coordinazione. La [regola per due oggetti](../../kb/core/input-structure.p0#L610)
  richiede un'asserzione binaria. Con *of* di mezzo, la via
  [preposizionale](../../kb/core/input-structure.p0#L1462) può dare un
  quadro con due entità. Quel quadro da solo non soddisfa la premessa
  della coordinazione, come mostra il [§IV del 70](2026-12-14-dove-si-perde-lo-gnomone.md#iv-perché-la-coordinazione-già-scritta-può-non-intervenire).
- In *in the museum* suppongo che il luogo riguardi l'esemplare.
  La sola appartenenza di *in* alle preposizioni non stabilisce né il
  referente né il ruolo. La stessa operazione di estendere il nome
  fino al token successivo non risolve nessuno dei due finali.

**Prima mossa mancante su questa via.** Costruire e confrontare ipotesi
su quale legame della prima prova possa ricevere il nuovo tratto.
Per esempio, provare se l'entità dopo *of* possa occupare il posto del
primo oggetto nella coordinazione, conservando operatore e fonte.
Questo è un candidato suggerito qui. La ricerca deve ancora ricavare
la corrispondenza e le sue condizioni. Confondere tutte le coppie di
entità con soggetto e oggetto darebbe un'estensione ingiustificata.

## V. Anche la potatura è una decisione da spiegare

**Funzionale.** Se la domanda chiede una parte qualsiasi e la piastra
è provata indipendentemente, posso tralasciare la ricerca di ulteriori
parti per quella risposta. Se la domanda chiede l'elenco, lo stesso
taglio perde lo gnomone. Se ritiro la prova della piastra, anche per
una parte sola devo riaprire la ricerca. Se il residuo può negare la
prima lettura, manca fin dall'inizio la premessa di indipendenza.

**Etica e morale.** Propongo di rappresentare in KB le condizioni, le
ragioni e la provenienza delle norme. Se una fonte è riservata e si
può dare un risultato senza identificarla, una norma può vietare di
rivelarne il nome. Si esclude quel passo anche se fosse il più rapido.
Restano da valutare i modi consentiti di rispondere. Il vincolo sulla
divulgazione lascia intatta la questione di che cosa sia vero.

**Ricorsione.** Ogni piano può aprire sottoproblemi. Anche i mezzi
scelti per verificare una premessa sono azioni da valutare, insieme
agli effetti della loro composizione. Per tagliare un intero ramo
occorre mostrare che ogni prosecuzione richiede il passo vietato o
fallisce lo scopo. Un giudizio incerto può sospendere l'azione e
aprire una ricerca sulle condizioni della norma. Un ciclo che torna
alla stessa premessa senza nuove prove la lascia irrisolta.

Anche una lezione che modifica una norma è un'azione. Propongo di
valutarla con le regole di revisione già in vigore, così che una
nuova eccezione non possa autorizzare la propria introduzione. Al
cambio di una norma vanno riesaminati i tagli che ne dipendevano.

Ci sono precedenti concreti. La [politica di rischio](../../kb/core/risk.p0#L30)
deriva divieti e usa l'assenza di prova di inammissibilità per le azioni
riconosciute. Le [lezioni di condotta](../../kb/core/conduct-lessons.p0#L72)
insegnano e ritirano vincoli su comportamenti già descrivibili. Una
disciplina generale per l'incertezza, la composizione e la revisione
delle norme resta da costruire.

## VI. Che cosa imparare campionando LLM reali

La [sonda sulle riparazioni](../../tests/sym/repair-20260816-105415.md#L42)
mostra un'insidia. A «come si scrive correttamente perche» il modello
corregge l'accento e offre una frase interrogativa d'esempio. L'etichetta
è `chiede+ripara` perché la [sonda](../../tests/probes/repair_probe.py#L112)
conta il punto interrogativo. Nei libri il modello chiede davvero un
dato che distingue i referenti. Qui l'utente non deve fornire nulla.
Addestrando la ricerca sull'etichetta si insegnerebbe una mossa fittizia.

Propongo di ricavare due stime distinte, entrambe correggibili.

| Domanda | Osservazione necessaria | Uso nella ricerca |
|---|---|---|
| Quale mossa tende a scegliere il modello? | Ripetizioni a contesto fissato, prima azione osservabile, modello e condizioni di campionamento | Ordinare le mosse candidate |
| Quanto aiuta cominciare con quella mossa? | Confrontare inizi diversi assegnati alla stessa situazione, poi lasciare proseguire con pari risorse e valutare l'esito con un criterio indipendente | Stimare il valore del seguito e il costo per arrivarci |

Per i libri si può variare solo il luogo del blu, mantenendo la stessa
domanda. Per valutare il chiarimento serve anche specificare che cosa
potrebbe rispondere l'interlocutore e quanto costa un turno. Tenere
separate le famiglie usate per imparare da quelle usate per giudicare
il trasferimento. Una mossa rara può essere decisiva. Una preferenza
appresa può rinviare la sua esplorazione senza dimostrare che sia da
scartare. La frequenza di un comportamento non gli dà autorità morale.

Le risposte pubbliche permettono di modellare strategie osservabili.
Due ricerche interne diverse possono produrre le stesse risposte.
Nemmeno il numero di turni esterni misura quante alternative siano
state esplorate internamente. Le due trascrizioni illustrano la
distinzione. Non bastano a stimare le due funzioni.

## VII. Il prossimo confine

Nel §III il bersaglio e l'operazione variano insieme fra le mosse.
La fase 2 richiede ora di ricavare dalla IR e dalla KB la lista
ordinata a ogni profondità, includendo anche coordinazioni e nuovi
legami quando applicabili. Quali conseguenze dei rami permettono di
preferire una lettura, conservare quella attuale o tenere aperte due
alternative? Un controllo utile è invertire l'ordine di visita e
verificare se, a parità di rami valutati e con un unico esito migliore,
la ricerca restituisce ancora la stessa scelta.

Il [72](2026-12-14-il-generatore-delle-mosse.md) propone una costruzione
per la lista. Il [73](2026-12-14-la-contromossa-dell-ignoto.md) applica
il controllo sull'ordine a quattro regole compatibili con *and*.
