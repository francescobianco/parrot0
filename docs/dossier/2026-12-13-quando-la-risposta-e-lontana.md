# 35. Quando la risposta è lontana

> **Statuto.** Trentacinquesimo testo della serie. Riprende un punto
> che il [capitolo 32](2026-12-13-cercare-in-una-conoscenza-che-cresce.md),
> §7, lasciava scoperto. La profondità, cioè i problemi nuovi la cui
> soluzione richiede molti passi. Si appoggia al
> [ventiquattresimo](2026-12-13-formazione-della-composizione.md) e al
> [venticinquesimo testo](2026-12-13-variazioni-legittime.md), che
> trattano come si trovano e come si variano le parti di un
> ragionamento, e non li ripete. La simulazione del §5 assume passi
> indipendenti, che è l'ipotesi più sfavorevole al riuso. Il §7 dice
> dove un sistema articolato resta indietro.

Il lavoro di un turno deve dipendere da ciò che il turno apre. Era la
regola del capitolo 32. Vale per un passo. Un problema nuovo ne
richiede molti, e nessuno ha preparato la strada.

Dieci passi, con tre candidati plausibili ciascuno, fanno quasi
sessantamila percorsi. Un modello linguistico non li enumera. Scrive
un passo, lo rilegge, scrive il successivo. Ogni tanto si accorge di
aver sbagliato e torna indietro.

**Che cosa serve a un sistema articolato per fare lo stesso, e che
cosa gli manca?**

## 1. Un problema è un luogo senza riempitivo diretto

Nel giro del [capitolo 29](2026-12-13-giro-intero.md) la stazione 4
cerca una derivazione per l'obbligo. Quando la trova in un passo, è
una domanda. Quando non la trova, è un arresto con la cosa mancante.

Un problema è il caso intermedio. Nessuna sorgente riempie il luogo
direttamente, ma esistono schemi che lo riempirebbero se altri luoghi
fossero pieni. Applicarne uno chiude il luogo di partenza e ne apre
altri.

> **Risolvere è sostituire un luogo che non si sa riempire con altri
> luoghi, finché restano solo luoghi che una sorgente riempie.**

Non è una definizione nuova. È la riduzione a sottoproblemi, detta con
gli oggetti del giro. Dirla così serve a una cosa. Ogni sottoproblema
eredita ciò che i luoghi hanno. Un'attesa, quindi un indirizzo. Un
titolo, quindi una ragione per essere aperto. Un residuo, se non si
chiude.

## 2. Il ragionamento lungo è una fila di passi corti

La regola del lavoro proporzionale al turno sembra vietare i
ragionamenti lunghi. Non li vieta. Chiede che siano fatti di passi
limitati, ciascuno dei quali lascia qualcosa.

Il capitolo 29, §5.1, chiedeva che ogni stato intermedio si potesse
dire. Quella proprietà serviva a rendere il turno interrompibile. Qui
ha un secondo uso. **Uno stato che si può dire si può anche rileggere.**
Il risultato di un passo, messo nel campo della conversazione, diventa
materiale per il passo successivo come lo sarebbe una frase dell'altro.

È ciò che i [primi testi](2026-11-15-teoria-dei-flussi.md) chiamavano
rientro. È anche ciò che fa un modello linguistico quando ragiona per
iscritto. Usa il proprio testo come memoria di lavoro.

Un ragionamento lungo diventa allora una sequenza di turni che il
sistema rivolge a se stesso.

| In un passo | Che cosa lascia |
|---|---|
| Si sceglie un luogo aperto con titolo | Quale, e perché quello |
| Si tenta un riempitivo entro la risorsa | Il riempitivo, oppure il residuo con la sua forma |
| Si scrive l'esito nel campo | Uno stato dicibile, con le sue dipendenze |
| Si aggiorna l'elenco dei luoghi aperti | Ciò che resta da fare |

Ne vengono tre proprietà che un calcolo unico e lungo non ha.

**Si può fermare dopo ogni passo**, e ciò che c'è si può dire.

**Si può riprendere**, perché l'elenco dei luoghi aperti è lo stato.

**Si può correggere a metà.** Se un passo successivo smentisce un
esito intermedio, la stazione 11 ritira ciò che ne dipendeva e solo
quello. Un modello che scrive il proprio ragionamento non ha questa
contabilità. Deve ricominciare, o proseguire sperando.

## 3. Che cosa guida la scelta del passo

Fra i luoghi aperti bisogna sceglierne uno, e fra gli schemi che lo
riempirebbero bisogna sceglierne uno. Un modello linguistico lo fa con
un giudizio graduato su che cosa di solito viene dopo. Un sistema
articolato ha quattro guide di altra natura.

**La specie attesa.** Ogni luogo dice che genere di cosa lo riempie.
Uno schema che produce un'altra specie non è un candidato. Il
ventiquattresimo testo mostrava quanto questo solo vincolo riduca le
composizioni possibili.

**Ciò che si sa della risposta prima di averla.** Lo stesso testo
ricavava vincoli da come la risposta deve cambiare se si rinominano
gli oggetti, e con quelli scartava intere famiglie di procedure senza
provarle. È una guida che non ha equivalente in chi procede per
abitudine.

**Quanto resta aperto.** Fra due passi, quello che lascia meno luoghi
aperti, o luoghi con un indirizzo più preciso, è preferibile. È una
misura grezza della distanza dalla fine. Non richiede esperienza.

**I precedenti.** Un problema risolto lascia la propria derivazione.
Il capitolo 32, §5, mostrava che si può conservare generalizzata, con
i ruoli aperti, senza contrarre debiti. È la guida più forte, e merita
un paragrafo.

## 4. Risolvere il nuovo rifacendo il vecchio

Davanti a un problema nuovo si cerca, per indirizzo, una derivazione
conservata che abbia chiuso un luogo della stessa specie. La si
ripercorre sul caso presente.

Di solito non passa tutta. A un certo punto una condizione che allora
valeva ora non vale. Il passo si arresta.

> **Ogni punto in cui il vecchio ragionamento non si applica al caso
> nuovo è un arresto, con il suo residuo. Il residuo è il
> sottoproblema.**

Non serve una procedura speciale per l'analogia. Serve trattare la
differenza fra i due casi come si tratta ogni altra cosa che manca. Il
resto della derivazione, prima e dopo il punto di rottura, si riusa.

Il costo cambia natura. Da capo, un problema di d passi con b
candidati per passo costa nell'ordine di b elevato a d. Ripercorrendo
un precedente che differisce in r punti, costa d passi di controllo
più r ricerche locali, ciascuna corta. Tutto dipende da r.

La [formazione della composizione](2026-12-13-formazione-della-composizione.md)
aggiunge un avvertimento che qui va ripetuto. Un precedente che passa
senza arrestarsi non è per questo l'unica via, né quella giusta. Il
giudizio «questa è la sola composizione» ha dipendenze proprie.

## 5. A quale grana conservare

Quanto è probabile che un problema nuovo somigli a uno risolto?
Dipende da che cosa si conserva.

Ho simulato un caso volutamente sfavorevole. Ogni problema è una
sequenza di otto passi. Ogni passo è estratto indipendentemente da
cinquemila tipi, con frequenze molto diseguali. Dopo un certo numero
di problemi risolti si presenta un problema nuovo e si guarda che cosa
del suo percorso è già stato incontrato.

| Problemi risolti | Problema intero già visto | Passi nuovi su otto | Nessun passo nuovo | Coppie di passi consecutivi nuove su sette |
|---:|---:|---:|---:|---:|
| 10 | 0% | 4,2 | 0% | 6,4 |
| 100 | 0% | 2,4 | 6% | 5,7 |
| 1.000 | 0% | 1,0 | 36% | 4,4 |
| 10.000 | 0% | 0,1 | 91% | 2,9 |
| 100.000 | 0% | 0,0 | 100% | 1,6 |

Tre cose si leggono nella tabella.

**I problemi interi non tornano mai.** Conservare soluzioni complete e
sperare di ritrovarle è inutile.

**I passi tornano presto.** Dopo mille problemi, uno nuovo ha in media
un solo passo mai visto. Dopo diecimila, quasi nessuno.

**Le disposizioni restano nuove.** Anche dopo centomila problemi, più
di una coppia di passi consecutivi su sette non si era mai vista in
quell'ordine. La novità di un problema sta nel modo in cui passi noti
si compongono.

Nel mondo i passi non sono indipendenti, e le coppie tornano più
spesso che in questo modello. La forma del risultato però dovrebbe
restare. **Con l'esperienza la difficoltà si sposta dal trovare i
passi al disporli.** È esattamente il problema che il
ventiquattresimo testo affronta, e la ragione per cui le sue guide,
la specie attesa e i vincoli noti prima della risposta, contano più
dei precedenti quando il problema è davvero nuovo.

Sulla grana, la tabella non decide. Decide l'economia del capitolo 32.
Si conserva un pezzo di derivazione quando il lavoro che fa
risparmiare supera quello che aggiunge. I pezzi che tornano spesso si
conservano da soli. Quelli lunghi e rari no.

## 6. Controllare costa meno che trovare

Una soluzione candidata si può verificare prima di dirla. Il
venticinquesimo testo parte proprio da come si controlla un piano. Qui
basta osservare che il controllo è una lettura. Si ripercorre la
derivazione sul caso e si guarda se ogni passo ha le sue condizioni.

Il giro dà al controllo un contenuto più ricco di «giusto o
sbagliato». La stazione 5 esamina ogni dipendenza della soluzione.

| Che cosa trova | Che cosa si può dire |
|---|---|
| Ogni passo poggia su conoscenza tenuta per via indipendente | La soluzione, senza riserve |
| Un passo è un uso a credito | La soluzione, e quale passo andrebbe controllato |
| Un passo dipende da un'assenza cercata solo in parte | La soluzione, e dove non si è guardato |
| Due derivazioni danno esiti diversi | Entrambe, con ciò che le separa |

È una differenza di sostanza rispetto a un ragionamento scritto in
prosa. Chi lo legge non sa quali passi fossero sicuri e quali tentati.
Chi lo ha prodotto, spesso, nemmeno. Una derivazione che porta con sé
i propri sostegni può dire **in quale punto conviene dubitare di
lei**.

## 7. Dove l'intuizione graduata resta avanti

**Valutare uno stato a metà.** Chi gioca bene a scacchi sente che una
posizione è buona senza saper dire perché. Il §3 dà come misura il
numero dei luoghi aperti. È povera. Due stati con gli stessi luoghi
aperti possono essere uno a un passo dalla fine e l'altro in un vicolo
cieco.

**Proporre il passo che nessun precedente suggerisce.** Le quattro
guide del §3 restringono. Nessuna inventa. Il
[tredicesimo testo](2026-11-15-inferenza-macroscopica.md) distingueva
fra proporre, che richiede un candidato nominabile, e nucleare, che
trova ciò che non sa giustificare. Qui la distinzione morde. Per un
problema la cui soluzione richiede un'idea, il sistema articolato ha
la ricerca entro la risorsa e nient'altro.

**Il registro è un proponente debole.** I capitoli 31 e 32 danno un
ordine fra candidati imparato dagli esiti. È la controparte interna di
un proponente graduato. Conta, per indirizzo, e ripiega sull'antenato.
È molto meno di ciò che un modello addestrato sa fare quando indovina
la mossa giusta in una situazione mai vista. Quanto meno, non lo so
dire.

L'[ottavo testo](2026-11-15-ipotesi-scomoda.md) poneva un bivio.
Trovare una dinamica discreta con le proprietà della continua, oppure
usare la forma articolata per dare sorgente, traccia e ritiro a una
competenza nata altrove. Questo capitolo è il punto in cui il bivio
pesa di più. Tutto ciò che riguarda il controllo, la correzione a
metà, il dire dove dubitare, sta dalla parte articolata e sta bene.
Ciò che riguarda l'idea sta dall'altra.

Il progetto ha scelto di non affidare il turno a un modello esterno.
La teoria non contraddice la scelta. Dice che cosa costa. Un sistema
così sarà forte dove un problema nuovo è una disposizione nuova di
passi noti, e sarà lento dove serve un passo che nessuno ha mai fatto.

## 8. Precedenti e debiti

- Newell e Simon, *Human Problem Solving*, 1972. La riduzione della
  differenza fra stato e fine come guida, e i protocolli di chi
  risolve ad alta voce.
- Korf, *Macro-Operators: A Weak Method for Learning*, Artificial
  Intelligence, 1985. Sequenze di passi conservate come un passo solo.
- Carbonell, *Derivational Analogy*, 1986. Risolvere un problema nuovo
  ripercorrendo la derivazione di uno vecchio e riparando dove non
  passa. Il §4 ne è la lettura in termini di arresto e residuo.
- Gentner, *Structure-Mapping: A Theoretical Framework for Analogy*,
  Cognitive Science, 1983. L'analogia come corrispondenza fra
  relazioni e non fra oggetti.
- Wei e altri, *Chain-of-Thought Prompting Elicits Reasoning in Large
  Language Models*, NeurIPS, 2022. Scrivere i passi intermedi migliora
  il ragionamento di un modello. Il §2 ne dà la controparte, con in
  più le dipendenze.
- Ellis e altri, *DreamCoder*, PLDI, 2021. Una libreria di pezzi
  riusabili che cresce dai problemi risolti, e un proponente
  addestrato che suggerisce quali provare. È l'esempio più chiaro
  della divisione del lavoro discussa nel §7.
