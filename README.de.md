# ⭐ StarTunes

![StarTunes, Rendering der fertigen Box](docs/img/cover.png)

**Figur auf den Stern stellen, und die Musik beginnt. Figur wegnehmen, und sie macht Pause.** Mehr muss ein kleines Kind nicht wissen.

StarTunes ist eine selbst gebaute Musikbox für kleine Ohren: ein freundlicher Würfel mit 13 cm Kantenlänge, zwei großen Tasten als Augen und einem Lautsprecher, der lächelt. Ohne Cloud, ohne Konto, ohne Abo. Lieder und Geschichten liegen auf einer SD-Karte in der Box, und du spielst sie im eigenen WLAN über den Browser auf.

**Oder Radio:** Auf der Webseite kannst du einer Figur auch einen von sieben Radiosendern geben: egoFM, Antenne Bayern, Rock Antenne, Bayern 2, Bayern 3, hr3 oder Deutschlandfunk. Er läuft live über dein WLAN, solange die Figur auf dem Stern steht. Bleibt sie dort stehen, läuft er, bis der Akku leer ist. Nachrichten und Werbung kann die Box nicht herausfiltern. Die Senderliste änderst du in [`startunes/radio.h`](startunes/radio.h).

![Die Webseite der Box mit Testdaten](docs/img/web-page-de.png)

*Die Webseite läuft auf der Box selbst, hier mit Testdaten. Lieder und ganze Ordner ziehst du einfach hinein. Eine neu gebaute Box startet auf Englisch, in den Einstellungen („Settings“) stellst du Webseite und Display auf Deutsch um.*

## ⚠️ Bitte zuerst lesen

Das ist ein **Bastelprojekt und kein geprüftes Spielzeug**. Nachbau und Nutzung geschehen auf eigene Gefahr.

- **Magnete** müssen fest im Druck eingeschlossen sein. Zwei verschluckte Magnete können ein Kind schwer verletzen.
- **Akku:** nur unbeschädigte Zellen mit Schutzschaltung. Nur bei ausgeschalteter Box und unter Aufsicht laden.
- **Lautstärke** im geschlossenen Gehäuse messen. Ziel: höchstens 75 dB(A) in 25 cm Abstand.
- **Nie USB am Display-Board anschließen, solange die Akkuseite Strom liefert.**
- Lass die fertige Box von einer fachkundigen Person prüfen, bevor ein Kind sie benutzt.

Noch nicht getestet: Radio über Stunden oder bei schwachem WLAN, gedrucktes Akkufach, Sturz, vollständiges Laden, Laufzeit, stundenlanger Schlaf, Stromverbrauch im Schlaf und Lautstärke. Das Aufwachen aus kurzem Schlaf durch Figur, Taste und Antippen ist getestet.

## Nachbauen

1. [Teile kaufen](docs/PARTS.md) und nachmessen
2. Board per USB anschließen, dann die Software aufspielen:

```bash
git clone https://github.com/mogrikid/startunes.git
cd startunes
./flash.sh
```

3. Mit dem WLAN **StarTunes-Setup** verbinden (Passwort steht auf dem Display) und dein WLAN auswählen
4. **http://startunes.local** öffnen, Chip an die Box halten, MP3s oder einen Ordner auf die Seite ziehen
5. Gehäuse [drucken](README.md#printing), [verdrahten](README.md#wiring) und mit der [Bauanleitung (PDF, englisch)](docs/build-guide.pdf) zusammenbauen

Lieber automatisch? Gib [diesen Prompt](docs/LLM_PROMPT.md) einem KI-Programmierassistenten auf deinem Computer.

Alle Einzelheiten stehen in der [englischen Anleitung](README.md).

## Lizenz

StarTunes steht komplett unter der [GPL-3.0](LICENSE): Software, Gehäuse, Schaltpläne und Anleitungen. Nachbauen, Ändern und Weitergeben sind erlaubt. Weitergegebene Änderungen müssen unter derselben Lizenz stehen. Es gibt keine Gewährleistung.
