# Gussy Up Genetic Face

**Mishka Midsummer · The Sims 2 Ultimate Collection · v0.2.0**  
**Programming languages** · [C](./face.c) for the ASI · SimAntics (BHAV) and Lua for the package interactions · Python for packaging and validation

[English](#english) · [Deutsch](#deutsch)

## English

Give a Sim a new face that future children can inherit, or make an earlier cosmetic surgery hereditary. This extension adds two actions to Christianlov’s Gussy Up menu. The original Plastic Surgery action stays available.

**[Download the complete UC ZIP](https://github.com/mishkamidsummer/GussyUpGeneticFace/releases/download/v0.2.0/GussyUpGeneticFace-0.2.0-UC.zip)** · [Release notes](https://github.com/mishkamidsummer/GussyUpGeneticFace/releases/tag/v0.2.0) · [SHA-256 checksums](./SHA256SUMS.txt)

<img src="./GussyUp-Menu-EN.png" width="660" alt="Gussy Up menu paths for editing the genetic face or making earlier surgery hereditary">

*Menu diagram with the in-game confirmation message.*

## Installation

**Windows · Ultimate Collection only.** This version does not support EA App / Origin Legacy or Steam Legacy. Genesis is optional. Back up your neighborhood before use. The mod writes facial data to the selected Sim’s character file.

Close the game. Download the ZIP above and extract both files. The package supplies the menu and the ASI saves the genetic face.

| File in the ZIP | Destination |
| --- | --- |
| `Christianlov_GussyUp.package` | The game’s `Downloads` folder. Replace any previous copy of Christianlov’s Gussy Up. |
| `MishkaMidsummer_GussyUp_GeneticFace_UC.asi` | The folder scanned by your ASI loader. If you use Genesis, place the ASI alongside the Genesis ASIs. |

Start the game with a working ASI loader. No INI or separate package download is required.

## In game

Click the Sim whose face you want to change and open **Gussy Up**.

| Menu action | Result |
| --- | --- |
| **Edit Genetic Face** | Opens the face editor. Confirm your changes to save the edited face as the Sim’s genetic face. Cancel to leave the genetic face unchanged. |
| **Make Previous Surgery Hereditary** | Copies a previously saved cosmetic face to the genetic face without reopening the editor. |

Only the selected Sim’s genetic face is updated. Existing children keep their faces. The added actions and messages support English and German.

## Troubleshooting

If the actions are missing, check for duplicate or outdated Gussy Up packages. If the menu reports that the ASI is missing, verify your edition and ASI loader. The Windows log is located at `%TEMP%\MishkaMidsummer_GussyUp_GeneticFace_UC.log`.

If a write cannot be verified, stop using that save and check a backed-up copy of the neighborhood. Removing the mod does not reverse genetic changes already written.

## Credits and verification

Original **Gussy Up** by **Christianlov**. Genetic Face extension by **Mishka Midsummer**. This release preserves the existing package and matching UC module byte for byte. Offline checks covered the two menu paths, cancellation, status messages and module matching. These checks do not establish live save behavior.

## Deutsch

<img src="./GussyUp-Menu-DE.png" width="660" alt="Die beiden Menüwege zum Ändern des genetischen Gesichts">

*Menüdiagramm mit der Bestätigung aus dem Spiel.*

**Nur für die Ultimate Collection unter Windows.** Vor der ersten Verwendung die Nachbarschaft sichern. Die Mod schreibt Gesichtsdaten in die Charakterdatei des gewählten Sims.

1. Das Spiel schließen und beide Dateien aus der ZIP entpacken. `Christianlov_GussyUp.package` in den Ordner `Downloads` legen. Eine vorhandene Fassung von Gussy Up ersetzen.
2. Die ASI aus derselben ZIP in den Ordner des ASI-Loaders entpacken. Wer Genesis verwendet, kann denselben Ordner nutzen.
3. Das Spiel mit ASI-Loader starten. Den gewünschten Sim anklicken und **Gussy Up** öffnen.

**Genetisches Gesicht bearbeiten** öffnet den Gesichtseditor. Nach der Bestätigung können künftige Kinder die neuen Gesichtszüge erben.

**Frühere Gesichts-OP vererbbar machen** übernimmt das bereits operierte Gesicht als genetisches Gesicht. Bereits geborene Kinder bleiben unverändert.

---

> **AI disclosure** · The new Genetic Face code and documentation were generated with AI. The original Gussy Up mod is Christianlov’s work.
>
> **KI-Hinweis** · Der neue Code für Genetic Face und die Dokumentation wurden mit KI erstellt. Die ursprüngliche Mod Gussy Up stammt von Christianlov.
