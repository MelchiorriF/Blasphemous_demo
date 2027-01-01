# Obiettivo del progetto
L'obiettivo era realizzare una piccola demo ispirata a un videogioco 2D in pixel art, ovvero Blasphemous, da cui ho preso in prestito alcuni degli asset di gioco. Mi sono limitato a inventare una breve prova di platforming, in cui il giocatore ha l'obiettivo di arrivare in fondo al percorso entro un certo tempo.

# Tappe e problemi riscontrati

### Tappa 1 / Tappa 2

Nella prima tappa del progetto ho costruito il game loop e posizionato il personaggio su fondo nero in un'animazione idle; nella seconda ho aggiunto il movimento laterale e l'animazione della camminata.

![Il gioco nelle prime fasi di sviluppo](risorse/image.png)
*Il gioco nelle prime fasi di sviluppo*

Fin da subito mi sono accorto che diversi spritesheet dei file di gioco di Blasphemous non hanno dimensioni standardizzate e non sono organizzati su una griglia. Per trovare e specificare le coordinate di ogni singolo frame, mi ha aiutato questo [strumento](https://github.com/HannesW101/pixel_perfect_tool#) trovato online.

![Spritesheet del salto](../assets/sprites/player/jumping.png)

*Spritesheet del salto*

### Tappa 3

Nella terza tappa ho aggiunto il salto e uno sfondo provvisorio, poi ho iniziato a fare le piattaforme con le loro collisioni.

![Il gioco alla terza tappa](risorse/Tappa3.gif)

*Il gioco alla terza tappa*

L'unica difficoltà è stata far combaciare la collisione nel codice con quella che visivamente doveva esserlo; si è trattato solo di centrare gli sprite del salto e della caduta.
Ho anche fatto in modo che la collisione fosse generosa per permettere di saltare all'ultimo momento.

### Tappa 4

Nella quarta tappa ho suddiviso il codice in più file e ho affrontato il problema di creare una mappa di gioco.

Blasphemous è strutturato su più livelli di profondità nelle scene, perciò per realizzare la mappa del livello ho creato due immagini: una per il layer fisico e una per le decorazioni. Poi ho codificato con i colori quali tipi di tiles andassero disegnati in ogni punto.

La struct del mondo conserva due matrici (riempite in base al colore delle immagini in ogni pixel) e le scorre per disegnare il livello ad ogni frame.

<img src = "../assets/map/layer1.png" alt = "Layer fisico della mappa" width = "279" style="image-rendering: pixelated;"> <img src = "../assets/map/layer2.png" alt = "Layer non fisico della mappa" width = "279" style="image-rendering: pixelated;">

*I due layer della mappa di gioco*

### Tappa 5

Successivamente ho aggiunto le collisioni con la mappa, per cui ho adottato un approccio diverso da quello usato precedentemente per le piattaforme.

La struct delle piattaforme controlla la posizione del giocatore in coordinate mondo, mentre per le pareti e i pavimenti ho ricondotto la posizione del giocatore al pixel di mappa corrispondente, per controllare se ci fosse una sovrapposizione.

![Grazie alle collisioni ho aggiunto la morte](risorse/Tappa5.gif)

*Grazie alle collisioni ho aggiunto la morte*

Un bug che ho risolto molto più avanti è stato il tunneling attraverso il pavimento: al posto di posizionare il giocatore sopra al blocco fisico che rileva la sovrapposizione, ho aggiunto un ciclo che trova il primo spazio vuoto verso l'alto (corrispondente al primo pixel bianco nell'immagine Layer1).

### Tappa 6

Nella tappa numero sei ho espanso la mappa e ho aggiunto dei vortici blu che se colpiti con un attacco fanno rimbalzare il giocatore.

<img src = "../assets/sprites/level/vortex.png" alt = "Texture del vortice inventata da me (non esistono in Blasphemous)" width = "120" style="image-rendering: pixelated;">

*Texture del vortice inventata da me (non esistono in Blasphemous)*

![Il vortice funziona come un doppio salto](risorse/Tappa6.gif)

*Il vortice funziona come un doppio salto*

### Tappa 7

Questa tappa è stata interamente o quasi dedicata al sonoro: ho recuperato tutti i suoni del gioco e ho selezionato quelli che mi piaceva aggiungere.

Una difficoltà che si è presentata più volte nel progetto è stata reperire tutti gli asset che volevo. Non trovandoli, ho dovuto in alcuni casi campionare sprite e suoni direttamente da dentro il gioco e rimaneggiarli con programmi esterni (Paint.NET, Ableton), il che ha allungato decisamente il processo.

Così è stato, ad esempio, per la musica. Non ho trovato da nessuna parte il loop già pronto, perciò ho dovuto registrare l'audio in gioco e poi creare il loop manualmente.

![Ci sono sei suoni diversi per i passi](risorse/image1.png)

*Ci sono sei suoni diversi per i passi*

### Tappa 8

Nell'ottava tappa ho finalmente aggiunto una schermata di avvio molto minimale e il timer con il tempo rimasto in un angolo, come elemento HUD.

![Schermata di avvio del gioco](risorse/image2.png)

*Schermata di avvio del gioco*

Dato che la vista principale del gioco è centrata sul personaggio, per aggiungere l'HUD in coordinate finestra ho dovuto salvare la vista del gioco, passare alla vista di default della finestra e poi rimettere le cose come prima.

![Il timer nell'angolo della visuale](risorse/image3.png)

*Il timer nell'angolo della visuale*

Un altro problema che ho affrontato in questa tappa è stato l'arrotondamento delle coordinate delle texture.
Quando la finestra veniva ridimensionata, alcuni frame davano problemi nella fase di draw: dato che le coordinate delle tiles erano float arrotondati, a volte si sovrapponevano o si venivano a creare delle "fessure".

![Esempio dell'effetto indesiderato](risorse/image4.png)

*Esempio dell'effetto indesiderato*

Per risolvere il bug ho dovuto usare una RenderTexture e renderizzare tutto nella risoluzione originale della finestra su un canvas nascosto, per poi mostrarlo.

```cpp
// Main loop
while (window.isOpen()) {
    
    ...

    // Render everything on the canvas
    canvas_view.setCenter({std::round(state.player.position.x), std::round(state.player.position.y)});
    canvas.setView(canvas_view);
    canvas.clear(sf::Color::Black);
    state.draw(canvas);
    canvas.display();

    // Draw the canvas on the actual window (adding letterboxing)
    window.clear(sf::Color::Black);
    window.setView(window_view);
    sf::Sprite canvas_sprite(canvas.getTexture());
    window.draw(canvas_sprite);
    window.display();
}
```
*Nuovo codice per la draw all'interno del main*

### Tappa 9

Andando avanti ho aggiunto una schermata di morte da cui poter riprovare il livello, anche questa adattata dai file di gioco originali.

![Schermata di morte](risorse/image5.png)

*Schermata di morte*

Un'altra aggiunta della nona tappa sono stati i pavimenti di vetro, che si rompono quando il giocatore ci passa sopra. Per le collisioni ho usato lo stesso metodo delle piattaforme, ma le texture non le ho trovate da nessuna parte, perciò le ho ricostruite a mano da diversi fermo immagine presi nel gioco.

<img src = "../assets/sprites/level/glass.png" alt = "Texture dei pavimenti di vetro" width = "442" style="image-rendering: pixelated;">

*Texture dei pavimenti di vetro*

### Tappa 10

Per finire ho ultimato la mappa, riscritto alcuni frammenti di codice e aggiunto il finale del livello con la schermata di vittoria.

![Schermata di vittoria](risorse/image6.png)

*Schermata di vittoria*

Testando il progetto su un altro computer ho poi notato un bug legato al framerate che mi era sfuggito: su macchine diverse l'altezza del salto cambiava.

Nel mio codice uso:
```cpp
window.setVerticalSync(true);
```
per limitare il numero di frame per secondo al refresh rate del monitor, perciò un computer con un monitor più lento del mio faceva update meno frequenti con delta_t maggiore.

Questo non provocava errori nel movimento laterale, perché lo aggiornavo tenendo conto del delta:
```cpp
// Move left and right
if (holding_left) position.x -= SPEED*delta;
if (holding_right) position.x += SPEED*delta;
```
Il problema nasceva nell'applicazione della forza di gravità, perché ad ogni update in cui il giocatore non è a terra faccio:
```cpp
// Free fall
velocity_y += GRAVITY*delta;
position.y += velocity_y*delta;
```
Al primissimo frame del salto, la velocità verticale viene già diminuita dalla gravità prima ancora di modificare la posizione del giocatore; quindi su una macchina più lenta il salto arrivava più in basso, perché il primo frame dava una velocità verticale minore, essendo delta più grande.

Invertire le due righe avrebbe solo reso il salto più alto (anziché più basso) del normale su una macchina più lenta.

Per risolvere il problema ho fissato un delta di un sessantesimo di secondo e ho aggiunto un ciclo per smaltire eventuale tempo in più facendo più update per ciclo del main loop.
```cpp
// Main clock
sf::Clock game_clock;
constexpr float FIXED_DELTA = 1.f / 60.f;
float accumulator = 0.f;

// Main loop
while (window.isOpen()) {
    
    ...

    // Update (clamp to avoid spiral of death)
    accumulator += std::min(game_clock.restart().asSeconds(), 0.20f);
    while (accumulator >= FIXED_DELTA) {
        state.update(FIXED_DELTA);
        accumulator -= FIXED_DELTA;
    }

    ...
}
```
In questo modo un monitor a 30 Hz fa il doppio degli update mentre uno a 120 HZ ne fa la metà, ma tutti con lo stesso delta_t fissato, perciò il salto è consistente.

# Codice esterno
Ho generato con Gemini la funzione handle del resize della finestra, le righe di codice per il fade-in della musica e quelle per fissare il framerate nel loop di gioco.

Inoltre ho usato Gemini per risolvere problemi di ambiente di sviluppo, capire meglio determinate funzioni di SFML (ad esempio come usare bene la viewport e cos'è un RenderTarget) e per ristrutturare al meglio il codice suddividendolo in più file.

# Crediti
"Blasphemous" (2019), sviluppato da The Game Kitchen, pubblicato da Team17.

Risorse usate:
- [texture](https://archive.vg-resource.com/thread-42071-post-686020.html#pid686020)
- [suoni](https://www.reddit.com/r/Blasphemous/comments/xnl62p/blashpemous_sound_files/)
- [font](https://fontstruct.com/fontstructions/show/2138043)