# 40. Quanto bisogna leggere

> **Statuto.** Quarantesimo testo della serie. Il
> [capitolo 39](2026-12-13-due-nuclei-a-confronto.md), §3.1, ha
> indicato una grandezza che decide se la teoria ha una scala
> praticabile, e ha detto di non conoscerne il valore. Questo capitolo
> non lo trova. Ne studia la forma su un modello. I conti dei §§2–4
> riguardano una distribuzione ipotetica fissata da me. Le quantità di
> testo attribuite alle persone e ai modelli sono ordini di grandezza
> citati a memoria. Nessuna misura su parrot0.

Il capitolo 39 lasciava una formula senza numeri.

> Testi da leggere = schemi necessari ÷ (schemi formati per testo ×
> frazione che regge alla revisione)

E una tesi. Un sistema che registra le proprie formazioni impara da un
caso ciò che gli basta un caso per imparare. Sarebbe il vantaggio che
compensa il non avere letto una biblioteca.

**Quanto vale, in testi risparmiati, imparare da un caso solo?**

## 1. Il modello

Supponiamo che leggere consista nell'usare schemi, e che gli schemi
abbiano frequenze d'uso molto disuguali. Pochi si usano di continuo,
moltissimi di rado. Prendo la forma più comune di questa
disuguaglianza. La frequenza dello schema di rango i è proporzionale a
1/i, oppure a 1/i^1,2 per una coda più leggera. Gli schemi sono
duecentomila. Il numero è arbitrario e il §3 dice che cosa cambia
variandolo.

Un apprendista ha un solo parametro. Forma uno schema dopo averne
incontrato r occorrenze.

- r = 1 è l'apprendista del capitolo 28. Un caso basta per formare,
  con i suoi debiti.
- r grande è un apprendista che corregge poco a ogni incontro e ha
  bisogno di ripetizioni.

Chiamo **copertura** la frazione degli usi futuri che cadono su schemi
già formati. È ciò che si sente leggendo. Quante volte su cento lo
schema che serve c'è.

Il modello tace su molte cose, e il §5 le elenca. Serve a una domanda
sola.

## 2. Che cosa dà il conto

Copertura attesa dopo un certo numero di occorrenze lette, per la
coda pesante.

| Occorrenze lette | r = 1 | r = 3 | r = 10 | r = 30 |
|---:|---:|---:|---:|---:|
| 1.000 | 0,43 | 0,31 | 0,21 | 0,12 |
| 10.000 | 0,61 | 0,49 | 0,39 | 0,30 |
| 100.000 | 0,79 | 0,67 | 0,57 | 0,48 |
| 1.000.000 | 0,94 | 0,85 | 0,75 | 0,66 |
| 10.000.000 | 1,00 | 0,99 | 0,93 | 0,84 |

Occorrenze necessarie per una copertura data.

| | r = 1 | r = 3 | r = 10 | r = 30 |
|---|---:|---:|---:|---:|
| Copertura 0,90, coda pesante | 0,48 milioni | 1,8 | 6,8 | 21 |
| Copertura 0,99, coda pesante | 3,4 milioni | 8,4 | 24 | 69 |
| Copertura 0,90, coda leggera | 0,07 milioni | 0,28 | 1,0 | 3,2 |
| Copertura 0,99, coda leggera | 5,3 milioni | 17 | 58 | 179 |

Si leggono tre cose.

**La copertura cresce col logaritmo della lettura.** Nella prima
tabella ogni riga legge dieci volte più della precedente e guadagna
circa la stessa quota, fra 0,15 e 0,18. Finché gli schemi non
finiscono. I primi mille incontri danno quasi metà della copertura. I
successivi nove milioni danno l'altra metà.

**Imparare da un caso vale un fattore, non un ordine di crescita.** Il
rapporto fra le colonne è vicino a r. Nelle due tabelle sta fra due
terzi di r e una volta e mezza r.

**La coda decide.** Passare da 0,90 a 0,99 costa sette volte tanto con
la coda pesante e settantacinque volte con quella leggera.

### 2.1 Perché il fattore è r

**Proposizione.** Se uno schema si forma quando il numero atteso dei
suoi incontri raggiunge r, l'apprendista con soglia r ha, dopo n
occorrenze, esattamente gli schemi che l'apprendista con soglia uno ha
dopo n/r.

*Dimostrazione.* Lo schema di frequenza p è formato quando n·p ≥ r,
cioè quando (n/r)·p ≥ 1. □

Il conto con gli incontri casuali al posto di quelli attesi si scosta
da r per la variabilità, come si vede nella tabella. La proposizione
dà la ragione dell'ordine di grandezza.

La conseguenza va detta senza abbellirla. **Imparare da un caso solo
non cambia la forma della curva. La sposta.** Se un apprendista per
ripetizione ha bisogno di trenta incontri, quello che impara da uno
legge un trentesimo. Un trentesimo di una biblioteca resta una
biblioteca.

## 3. Che cosa sposta davvero la curva

La forma viene dalla disuguaglianza delle frequenze e dal numero degli
schemi. Tre cose la cambiano.

**Quanti sono gli schemi.** Con la coda pesante, la lettura necessaria
per una copertura data cresce in proporzione al numero degli schemi.
Fra cinquantamila e quattrocentomila schemi, ogni raddoppio la
moltiplica per un fattore fra 1,9 e 2,1. Dimezzare gli schemi dimezza
la lettura. Con la coda leggera e copertura 0,90 il fattore scende a
1,4, perché la copertura è fatta quasi tutta dagli schemi comuni. Qui
sta il
guadagno grande, ed è la scommessa
dell'[undicesimo testo](2026-11-15-altezza-dei-gradini.md). Schemi più
alti sono meno numerosi, perché uno ne sostituisce molti. Il
[capitolo 35](2026-12-13-quando-la-risposta-e-lontana.md) ne dava un
esempio in piccolo. Gli interi non si ripetono mai, i passi sì.

**A quale livello si conta la copertura.** La tabella conta gli usi
singoli. Una frase ne richiede molti. Con venti usi per frase e
copertura 0,94, una frase su tre si legge senza arresti. Con 0,99,
quattro su cinque. Per leggerne nove su dieci serve 0,995.

Detto così sembra una condanna. Non lo è, per come è fatto il giro del
[capitolo 29](2026-12-13-giro-intero.md). Un arresto dentro una frase
non è una frase persa. È un luogo aperto, con il resto della frase
intorno a dire che specie di cosa manca. È l'occasione di formazione
più economica che ci sia. Il conto del §2 la tratta come un incontro
qualsiasi. Sottovaluta dunque l'apprendista che sa leggere intorno ai
propri vuoti.

**Che cosa si fa dei debiti.** Questo punto è proprio della teoria, e
il modello del §1 non lo vede.

## 4. Il debito, il caso raro e la memoria

Uno schema formato da un caso solo ha debiti. Per pagarne uno serve un
caso in una casella precisa, quella in cui la differenza compare da
sola. Se quella casella capita in una frazione q degli incontri con lo
schema, aspettarla costa in media 1/q incontri.

Per uno schema raro e una casella rara l'attesa è lunghissima. Un
apprendista che forma da un caso e poi aspetta di incontrare per caso
i contrasti ha, di fatto, una soglia r dell'ordine di 1/q. Il
vantaggio del §2 scompare.

Lo salvano tre cose, e sono tre richieste che i capitoli hanno già
fatto per altre ragioni.

**Gli episodi conservati.** Quando il debito si apre, i casi già letti
sono in memoria. La richiesta del capitolo 28, §4, li interroga. Dopo
n incontri con lo schema, la casella è già stata vista almeno una
volta con probabilità 1 − (1 − q)^n. Chi conserva gli episodi paga i
debiti con la lettura passata. Chi conserva solo gli schemi deve
ricominciare ad aspettare.

**Il debito come attesa.** Il capitolo 28, §7.2, osservava che un
debito aperto trasforma una frase qualsiasi in una prova. Il caso raro
viene riconosciuto quando passa, anche in un testo che parla d'altro.

**Il titolo.** Non tutti i debiti vanno pagati. Quelli da cui nessuna
risposta dipende restano aperti senza danno. Il lavoro si concentra
dove gli schemi si usano, cioè sulla parte alta della distribuzione,
che è anche quella in cui i casi arrivano in fretta.

Ne viene una precisazione della tesi del capitolo 39.

> **Imparare da un caso vale un fattore r solo per chi conserva gli
> episodi e tiene i debiti aperti come attese. Per chi conserva solo
> gli schemi, vale molto meno.**

È una ragione in più, e quantitativa, per le voci 5 e 6 del nucleo
del [capitolo 38](2026-12-13-che-cosa-non-si-impara.md).

## 5. Le grandezze in gioco

Tre ordini di grandezza, tutti a memoria e tutti incerti di un fattore
dieci.

| | Parole incontrate |
|---|---:|
| Una persona, fino all'età adulta | Fra cento milioni e un miliardo |
| Un modello di frontiera, in addestramento | Migliaia di miliardi |
| Rapporto | Da mille a diecimila |

Il rapporto fra i due è molto più grande di qualunque r plausibile.
Una persona, dunque, non raggiunge la propria competenza soltanto
perché impara da meno ripetizioni. La raggiunge con molti meno schemi
di quanti un modello ne debba rappresentare, oppure con qualcosa che
la lettura non dà. Le persone hanno un corpo e un mondo, e un sistema
che legge no. Il
[capitolo 34](2026-12-13-imparare-da-cio-che-i-testi-tacciono.md)
riguarda proprio ciò che i testi tacciono perché chi scrive lo
suppone visto.

Per un sistema che legge un testo alla volta, il conto del tempo è
semplice. Cento milioni di parole sono cinque milioni di frasi da
venti parole.

| Tempo per frase | Tempo per cento milioni di parole |
|---:|---:|
| Un decimo di secondo | Sei giorni |
| Un secondo | Due mesi |
| Dieci secondi | Un anno e mezzo |

La scala di una persona è dunque raggiungibile, se una frase si legge
in circa un secondo e se il tempo per frase non cresce con ciò che si
sa. Il secondo «se» è il
[capitolo 32](2026-12-13-cercare-in-una-conoscenza-che-cresce.md). La
scala di un modello di frontiera non è raggiungibile per questa via, a
nessuna velocità ragionevole.

Questo fissa l'obiettivo meglio di come la serie lo aveva detto.

> **Il sistema non può sapere ciò che sa un modello di frontiera. Può
> mirare a imparare come impara una persona, dalla quantità di lingua
> che una persona incontra.** Paragonabile, per il ragionamento.
> Minore, e dichiaratamente, per l'estensione di ciò che si sa.

Il capitolo 37 misurava il confronto per famiglie. Questa conclusione
dice su quali famiglie la teoria promette e su quali no.

## 6. Che cosa il modello non vede

- **Gli schemi non sono indipendenti.** Uno schema alto si forma da
  schemi più bassi già formati. L'ordine conta, e il modello lo
  ignora. Può aiutare, perché ciò che serve è già pronto, o nuocere,
  perché un errore in basso si propaga.
- **La revisione.** Il terzo termine della formula, la frazione che
  regge, non compare. Uno schema formato da un caso e poi ritirato è
  lettura spesa.
- **La scelta dei testi.** Il modello estrae a caso. Un apprendista
  che sceglie che cosa leggere, o un maestro che sceglie per lui,
  cambia la distribuzione. È ciò che fa un curriculum, e può valere
  più di r.
- **Il numero degli schemi è fissato.** In una lingua vera cresce con
  la lettura, senza un tetto visibile.
- **Formare ha un costo.** Il modello conta gli incontri e non il
  lavoro fatto a ogni incontro.

Il conto dà dunque una forma, non una previsione. La forma dice dove
guardare quando ci saranno misure.

## 7. Che cosa misurare per primo

Tre numeri, nell'ordine in cui diventano disponibili.

1. **La curva di copertura.** Leggendo un testo nuovo dopo n testi,
   quale frazione degli usi trova uno schema formato. Se cresce col
   logaritmo, la pendenza dice quanto manca. Se si appiattisce presto,
   gli schemi sono troppo bassi e ne servono troppi.
2. **La frazione degli arresti che diventano formazioni.** Di cento
   vuoti incontrati, quanti lasciano uno schema nuovo che regge alla
   lettura successiva.
3. **Il tempo per frase al crescere di ciò che si sa.** Deve restare
   piatto.

Con questi tre si calcola quanto tempo serve per la scala del §5. È il
conto che dice se continuare.

## 8. Precedenti e debiti

Citati a memoria.

- Zipf, *Human Behavior and the Principle of Least Effort*, 1949. La
  disuguaglianza delle frequenze.
- Heaps, *Information Retrieval*, 1978. La crescita del vocabolario
  con la lunghezza del testo.
- Hart e Risley, *Meaningful Differences*, 1995, e le stime successive
  sulla quantità di lingua che un bambino sente. L'ordine di grandezza
  del §5 viene da lì e dalle stime sulla lettura degli adulti.
- Lake, Salakhutdinov e Tenenbaum, *Human-level Concept Learning
  through Probabilistic Program Induction*, Science, 2015.
  L'apprendimento di un concetto da un esempio.
- Bengio, Louradour, Collobert e Weston, *Curriculum Learning*, 2009.
  L'ordine dei casi come variabile.
- Warstadt e altri, *BabyLM Challenge*, 2023. Il tentativo di
  addestrare modelli linguistici sulla quantità di testo che incontra
  una persona. È il precedente più vicino all'obiettivo del §5.
