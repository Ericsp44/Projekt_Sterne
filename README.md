# Usage

1. You have to manually add the picture into the data folder.
2. Then type `make run` into your terminal.

# Git: Branches, Merge, Switch/Checkout
 
## Was ist ein Branch?
 
Ein Branch ist eine **eigene Entwicklungslinie**: ein beweglicher Zeiger auf einen Commit. Du kannst darauf Änderungen machen, ohne `main` anzufassen. Wenn die Arbeit fertig ist, bringst du sie per **Merge** zurück.
 
```
main:     A --- B --- C
                 \
feature:          D --- E
```
 
`HEAD` zeigt darauf, auf welchem Branch du gerade stehst.
 
## Branches anzeigen
 
```sh
git branch                 # lokale Branches (* = aktueller)
git branch -r              # Branches auf dem Remote (origin/...)
git branch -a              # beide
git branch --show-current  # nur der aktuelle Name
```
 
## Branch erstellen und wechseln
 
| Ziel | Befehl (modern) | Befehl (klassisch) |
|---|---|---|
| Zu bestehendem Branch wechseln | `git switch name` | `git checkout name` |
| Neuen Branch erstellen **und** wechseln | `git switch -c name` | `git checkout -b name` |
| Neuen Branch von bestimmtem Punkt | `git switch -c name origin/name` | `git checkout -b name origin/name` |
| Neuen Branch nur erstellen (ohne Wechsel) | `git branch name` | `git branch name` |
 
- `-c` bei `switch` bedeutet *create*, `-b` bei `checkout` bedeutet *branch*. Beides macht dasselbe.
- `git switch` ist der neuere Befehl nur für Branches. `git checkout` kann zusätzlich Dateien wiederherstellen, deshalb ist es unübersichtlicher.
- Uncommittete Änderungen, die mit dem Ziel-Branch kollidieren, blockieren den Wechsel. Dann erst `git commit` oder `git stash`.
## Branch löschen (`-d`)
 
`-d` gehört zu `git branch`, nicht zu `checkout`:
 
```sh
git branch -d name         # löschen, nur wenn er schon gemergt ist (sicher)
git branch -D name         # erzwingen, auch wenn nicht gemergt (Commits können verloren gehen)
git push origin --delete name   # Branch auf dem Remote löschen
```
 
Den Branch, auf dem du gerade stehst, kannst du nicht löschen. Erst wechseln.
 
## Mergen
 
Du stehst auf dem **Ziel**-Branch und holst den anderen hinein:
 
```sh
git switch main
git merge feature          # feature wird in main gemergt
```
 
- **Fast-forward:** Wenn `main` seit dem Abzweigen nichts Neues hat, wird nur der Zeiger vorgeschoben, es gibt keinen Merge-Commit.
- **Merge-Commit:** Haben beide Seiten neue Commits, entsteht ein Commit, der beide Linien verbindet.
- **Konflikt:** Git markiert die Stelle in der Datei:
```
<<<<<<< HEAD
dein Stand
=======
Stand des anderen Branches
>>>>>>> feature
```
 
Datei so bearbeiten, wie sie am Ende aussehen soll, Markierungen entfernen, dann:
 
```sh
git add datei.c
git commit                 # schließt den Merge ab
git merge --abort          # oder: alles abbrechen
```
 
## Remote-Branch lokal holen, ohne zu mergen
 
```sh
git fetch origin                       # holt nur, verändert deine Branches nicht
git switch Filter_Eric                 # legt lokalen Branch an, der origin/Filter_Eric folgt
git log origin/Filter_Eric --oneline   # nur anschauen
```
 
`git pull` = `git fetch` + `git merge`. Willst du nicht mergen, nimm `fetch`.
 
## Pushen
 
```sh
git push -u origin name    # neuer Branch, merkt sich den Remote-Branch
git push                   # danach reicht das
```
 
## Historie ansehen
 
```sh
git log --oneline --graph --decorate --all
git log --merges --oneline
```
 
## Typischer Ablauf
 
```sh
git switch -c mein-feature       # Branch anlegen
# ... arbeiten ...
git add .
git commit -m "Beschreibung"
git push -u origin mein-feature
 
git switch main
git pull
git merge mein-feature
git push
 
git branch -d mein-feature       # aufräumen
```
