# 62. Scoprire che cosa contare

> **Statuto.** Teoria della formazione di una rappresentazione. Il §II
> dà un criterio locale per controllarla. I §§III–IV ne costruiscono una
> in un campo dichiarato, senza ricevere la grandezza cercata in ingresso.
> Il confronto con parrot0 è una lettura delle clausole a `d6233757`.

Nel [capitolo 61](2026-12-13-formare-il-prossimo-passo.md) siamo partiti
da un giudizio che il soggetto sa dare, «qui posso già concludere».
Risalendo dai successori abbiamo ottenuto classi di problemi che
richiedono lo stesso numero di passi nel caso peggiore. A quel punto
abbiamo riconosciuto noi che, nella famiglia delle verifiche individuali,
bastava contare le alternative.

Il verbo *riconoscere* nasconde due lavori distinti. Prima bisogna
scoprire **quali cose debbano valere per una sola**. Poi bisogna capire
perché contandole si ottenga l'informazione che la ricerca produceva
a caro prezzo. Possiamo fare entrambe le cose partendo dalle operazioni?

## I. Che cosa dovrebbe diventare capace di fare il soggetto

Consideriamo un soggetto che sappia già risolvere un problema esaminando
i seguiti possibili. Dopo aver imparato, su una situazione nuova, dovrebbe
poter anticipare se le risorse bastano, esibire una prima mossa adeguata e
indicare quale cambiamento renderebbe inaffidabile la previsione. Il costo
del riconoscimento del caso va incluso nel confronto.

Una distinzione è osservabile anche a risposte finali identiche. Aggiungere
un'altra descrizione della stessa alternativa può complicare la lettura,
lasciando invariato il lavoro per identificarla. Aggiungere un'alternativa
distinta può aumentare quel lavoro anche se la descrizione ha la stessa
lunghezza. La differenza fra le due aggiunte dipende da che cosa il
soggetto debba concludere e da che cosa possa fare.

## II. Controllare una misura guardando un passo solo

Sia s uno stato del problema. È conclusivo quando l'impegno può essere
soddisfatto subito. A ogni operazione disponibile a corrisponde un insieme
non vuoto di successori possibili. Un passo costa uno. Lo stato comprende
le risorse che condizionano le operazioni future. Teniamo separato il
numero di passi di cui vogliamo conoscere il minimo. Ogni esito è
riconoscibile dal soggetto e determina quale stato dovrà trattare dopo.

Cerchiamo una grandezza intera non negativa r(s) che dia il minimo numero
di passi sufficienti nel caso peggiore. Una candidata può venire da una
relazione, da una quantità, da un vincolo. Bastano tre verifiche sull'intero
campo, chiuso rispetto ai successori possibili.

1. **Conclusione.** r è zero esattamente negli stati conclusivi.
2. **Possibilità.** Da ogni stato non conclusivo c'è un'operazione i cui
   esiti portano tutti a valori di r al più uguali a r(s) − 1.
3. **Necessità.** Da ogni stato non conclusivo, per ciascuna operazione
   disponibile c'è almeno un esito possibile il cui valore di r è maggiore
   o uguale a r(s) − 1.

**Dimostrazione.** Scegliendo ogni volta una delle operazioni del punto 2
si arriva a zero in al più r(s) passi. Per il punto 3, qualunque piano si
scelga, esiste un seguito in cui a ogni passo si guadagna al massimo una
unità. Prima di r(s) passi lungo quel seguito il valore è ancora positivo.
Il punto 1 dà il risultato in entrambi i versi.

I primi due punti autorizzano già un piano entro un limite. Il terzo
serve a dire che un limite più stretto è impossibile. Sono le due
direzioni del [capitolo 60](2026-12-13-quando-basta-una-parte.md).
È la forma a costo unitario del ragionamento
[minimax sui cammini di costo minimo](https://web.mit.edu/dimitrib/www/Robust_SP_Semicontractive.pdf).
Dove nessun piano finito è garantito, una r finita non può superare tutti
i controlli.

Questo ci dà un modo di imparare. Possiamo contestare una misura
**senza conoscere il costo ottimo del problema intero**. Basta un errore
sugli stati conclusivi, uno stato in cui nessun passo garantisce il
progresso promesso, oppure una mossa che garantisce più progresso di
quanto la misura dichiari possibile. Ogni errore lascia un'obiezione
diversa. Certificare i tre punti su tutti gli stati può naturalmente
essere costoso quanto la ricerca. Ci interessa il caso in cui la prova
si faccia una volta sulla forma delle operazioni.

## III. Ricavare le unità dalle operazioni

Prendiamo una popolazione finita di descrizioni elementari. Una riga
rappresenta una possibilità, più righe possono riferirsi alla stessa
alternativa. Sono date le verifiche binarie che il soggetto può eseguire
e la legge che assegna a ciascuna riga l'esito di ciascuna verifica.
Ogni verifica conserva le righe compatibili con l'esito. Le altre
verifiche rimangono disponibili. Non diamo un identificatore di alternativa.

**Prima formazione.** Riuniamo due righe se tutte le verifiche danno su
di esse gli stessi esiti. Si può costruire il raggruppamento partendo da
un solo gruppo e dividendolo ogni volta che una verifica varia al suo
interno. Il risultato finale è indipendente dall'ordine delle verifiche.
Due righe restano insieme esattamente quando non è mai stato possibile
dividerle.

È ancora una classificazione per ciò che si può osservare. Bisogna
confrontarla con il fine. Servono due controlli distinti.

- **Sul fine.** Su ogni insieme residuo raggiungibile, si può concludere
  esattamente quando rimane un solo gruppo. Se due righe inseparabili
  richiedono risposte incompatibili, il repertorio è insufficiente. Se
  gruppi distinti ammettono una risposta comune, identificarli tutti può
  costare più del necessario.
- **Sulle verifiche.** Ogni verifica informativa separa un gruppo da
  tutti gli altri. Dove rimangono almeno due gruppi deve essere disponibile
  almeno una tale verifica. Le verifiche costanti sono ammesse.

Questi controlli dichiarano il campo in cui ora ragioniamo. Nel caso
di un'identificazione univoca, il controllo sul fine si riduce a
confrontare le coppie di righe per identità dell'esito richiesto e per
identità degli esiti osservabili. Se più risposte sono ammesse, vale
la cautela sugli insiemi del [capitolo 20](2026-12-13-pertinenza-e-scelta.md).

**Seconda formazione.** Cerchiamo una quantità che si annulli alla
conclusione e scenda di un passo nel ramo che lascia più lavoro. Indicando
con k il numero dei gruppi rimasti, la quantità cercata vale zero a k = 1.
Per k maggiore di uno una buona verifica lascia un gruppo oppure k−1
gruppi. Nel ramo più lungo, risalendo di un passo, la quantità deve
aumentare di uno. La successione che comincia da zero e cresce così dà

    r = numero dei gruppi rimasti − 1.

Il §II la certifica. Il controllo sul fine dà il punto 1. La verifica
informativa dà il punto 2. Ogni verifica lascia in almeno un ramo k−1
gruppi o più, che dà il punto 3. La prova copre anche popolazioni di
dimensioni mai incontrate, purché valgano le due condizioni.

Una nuova operazione che divida sei gruppi in tre e tre viola il punto 3.
Le vecchie verifiche garantiscono ancora di concludere in cinque passi.
Si perde la ragione per dire che ne occorrano cinque. Una nuova
operazione che separi due righe dello stesso gruppo richiede invece di
riesaminare l'unità stessa. La revisione ha due destinatari diversi.

## IV. Come trovare una descrizione breve dei gruppi

La prima formazione potrebbe richiedere tutte le verifiche su tutte
le righe. Cerchiamo una descrizione che permetta di riconoscere i gruppi
leggendo solo pochi rapporti già disponibili. Un attributo può essere
una posizione della riga, l'esito di una relazione nota o di una loro
composizione definita. Per ora richiediamo valori univoci e noti.

1. Scartiamo come parte della chiave ogni attributo che cambia fra due
   righe dello stesso gruppo.
2. Per ogni coppia di righe di gruppi diversi raccogliamo gli attributi
   rimasti che la distinguono.
3. Una raccolta di attributi è una chiave esatta se tocca tutti gli
   insiemi del punto 2.

Infatti il primo controllo impedisce che una sola unità venga contata
più volte. Il terzo impedisce che due unità diverse vengano fuse.
L'argomento sulle coppie riprende la tecnica delle
[matrici di discernibilità](https://cdn.aaai.org/KDD/1995/KDD95-034.pdf).
Qui vogliamo riprodurre le unità ricavate dagli effetti delle operazioni.
Per questo ci serve anche il divieto del punto 1.

Se un insieme del punto 2 è vuoto, abbiamo due righe che richiedono
una distinzione assente dal repertorio di attributi. La verifica che
aveva separato le righe fornisce già una distinzione più costosa.
Si può risalire dalla sua condizione attraverso le relazioni che la
producono, come nel [capitolo 19, §4](2026-12-13-conoscenza-viva-e-stato.md).
Questo specifica quale rapporto cerchiamo di esprimere a minor costo.

### Una famiglia in cui il sistema può ricavare anche la chiave

Una riga ha campi u, v e w. Sono possibili tutte le combinazioni dei
valori nei tre campi, con almeno due valori ciascuno. Le verifiche
disponibili dipendono da due parametri i e j. Il loro esito positivo
richiede insieme u = i e v = j. Tutte le coppie di parametri sono
accessibili. Il fine richiede di identificare la combinazione segnalata
dalla verifica positiva. I nomi delle verifiche o delle colonne non
specificano una chiave.

Con u e v fermi si può cambiare w senza modificare alcun esito.
Il punto 1 elimina w. Due righe diverse soltanto per u danno un insieme
di separatori che contiene il solo u. Altrettanto accade con v. Gli
insiemi del punto 2 obbligano a scegliere entrambi. Nel repertorio dei
tre campi la chiave minima è dunque unica. **Il lavoro residuo si ottiene
contando le coppie distinte**, anche quando il numero di descrizioni
per coppia varia nei sottoinsiemi da trattare.

Per trovare questa chiave su dati conservati bastano le coppie testimoni.
Per garantirla su casi futuri serve la legge delle verifiche. Se w avesse
sempre coinciso con u nei dati, entrambi avrebbero potuto superare il
controllo sui casi visti. La verifica con u e v fermi e w diverso
diventerebbe una precisa richiesta di esperienza, purché la variazione
sia possibile. Quando la legge è data, si può già dedurne la risposta.

### Che cosa evita di nascondere la soluzione nel generatore

Il seme in questa costruzione comprende il giudizio di conclusione, la
possibilità di confrontare esiti, la descrizione delle operazioni, un
repertorio di attributi e una preferenza per una rappresentazione meno
costosa. Per una famiglia finita di attributi si possono esplorare
le chiavi per costo crescente, conservando quelle a pari merito. Cercare
la migliore può richiedere un numero esponenziale di sottoinsiemi.

La procedura produce quali righe riunire, quali campi conservare e quali
cambiamenti farebbero fallire il risultato. L'idea di cercare una misura
intera e il modo di formare le chiavi sono parte della teoria proposta.
L'invenzione autonoma di questi stessi modi di cercare rimane da spiegare.

## V. Che cosa bisogna conservare per riusare il risultato

La conoscenza acquisita ha almeno cinque componenti.

| Componente | Quale lavoro permette |
|---|---|
| Definizione delle unità e chiave economica | Ritrovare gruppi e rappresentanti in una situazione nuova |
| Legame fra un gruppo e le mosse concrete | Passare dalla previsione dei passi alla loro esecuzione |
| Legge degli esiti, fine, campo di copertura | Rifare le tre verifiche del §II se cambia una premessa |
| Coppie che separavano le chiavi concorrenti | Riesaminare una preferenza alla comparsa di una nuova relazione o al ritiro di una fonte |
| Costi di formazione, lettura, manutenzione e ripresa | Stabilire se conviene usare la forma breve |

Se costruire e giustificare la forma breve costa F, ogni uso ordinario
risparmia d rispetto alla via precedente e nel periodo considerato
revisioni e controlli aggiuntivi costano M, il vantaggio su N usi richiede
N × d > F + M, assumendo costi comparabili e d costante. Conta anche il
costo di trovare la mossa concreta. Prevedere la durata può essere
economico anche dove costruire il piano rimane costoso.

La cardinalità da sola perde il nome del superstite. Il sistema può usarla
per decidere quanto lavoro resta, mantenendo accessibili gli oggetti per
decidere che cosa fare. È qui che la forma breve resta compatibile con
la conoscenza viva del progetto.

## VI. Risalire dalle regole di parrot0

Ci sono luoghi in cui la scelta dell'unità cambia già una conseguenza
nelle clausole.

- In [bridges.p0, righe 111–116 e 133–140](../../kb/core/bridges.p0)
  `bridge_support_pair` riporta le coppie allo stesso verso. Nel caso
  inverso scambia gli argomenti quando cambia il verso del ponte.
  `bridge_support` raccoglie le coppie distinte e la proposta confronta
  il numero con una soglia. Il numero di registrazioni grezze avrebbe un
  altro significato. Qui l'autore ha già espresso la normalizzazione.
- In [procedures.p0, righe 1177–1191](../../kb/core/procedures.p0)
  `collection_kinds_in` raccoglie parti distinte mentre
  `collection_per_side_in` conserva le molteplicità dei valori da
  sommare. Uguali quantità riferite a parti diverse contribuiscono più
  volte. La distinzione fra `findall` e `findall_bag` è documentata
  nella [sintassi del progetto](../parrot-p0-syntax.md).
- Nello stesso [procedures.p0, righe 1949–1984 e 2017–2128](../../kb/core/procedures.p0)
  `eval_rel` interpreta costruttori di relazioni. `norm_expr` e
  `flip_norm` possono riportare espressioni diverse a una forma comune.
  `structural_def` raccoglie le definizioni alternative del nome e
  `functional_form` può ricavare la funzionalità di una composizione
  da quella dei due operandi. Una proprietà della costruzione può così
  precedere l'enumerazione dei suoi casi. Il ragionamento richiede il
  campo in cui la definizione rappresenta effettivamente la relazione,
  comprese le eventuali vie ulteriori.

Sono disponibili almeno tre ingredienti della discesa, il trattamento
dell'identità, le aggregazioni e alcune proprietà dedotte dalla forma.
Per attribuire il circuito di formazione occorrerebbe collegare le
differenze fra esiti alla ricerca di una chiave e alle condizioni del
suo riuso. Le clausole citate danno esempi di chiavi e leggi già scritte.
La loro lettura non dimostra l'acquisizione autonoma di quel collegamento.

Il [capitolo 63](2026-12-13-ricordare-per-correggersi.md) segue la
stessa domanda quando cambia la conoscenza. Una misura che basta oggi
può essere troppo povera per aggiornarsi domani.
