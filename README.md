*This project has been created as part of the 42 curriculum by sfeijoei, maxcote, mvignes.*

# ft_irc

Un serveur IRC écrit en C++98, à trois, dans le cadre de l'École 42. Il accepte plusieurs clients en même temps sur un seul processus, sans thread, avec une unique boucle `poll`, et il se pilote avec un vrai client IRC : nous avons pris Irssi comme référence.

![Le serveur et deux clients Irssi](assets/demo.gif)

*En haut le journal du serveur, en bas deux clients Irssi. Alice crée le salon, change le sujet, le verrouille avec `+t`, donne les droits d'opérateur à Bob puis l'expulse. À la fin, le serveur est arrêté avec Ctrl-C.*

> Le README d'origine du projet, en anglais, avec la référence détaillée de chaque commande, est dans [`README.en.md`](README.en.md).

## Sommaire

- [Fonctionnalités](#fonctionnalités)
- [Installation](#installation)
- [Utilisation](#utilisation)
- [Commandes](#commandes)
- [Comment ça marche](#comment-ça-marche)
- [Ma contribution](#ma-contribution)
- [L'équipe](#léquipe)
- [Ce que j'ai vérifié](#ce-que-jai-vérifié)
- [Défauts connus](#défauts-connus)
- [Structure du projet](#structure-du-projet)
- [Ressources](#ressources)
- [Auteurs](#auteurs)

## Fonctionnalités

- Plusieurs clients en même temps, sockets non bloquantes, une seule boucle `poll` pour tout : connexions, lectures et envois.
- Authentification par mot de passe, puis pseudo et nom d'utilisateur (`PASS`, `NICK`, `USER`).
- Salons : rejoindre, quitter, discuter, messages privés entre utilisateurs.
- Opérateurs de salon : `KICK`, `INVITE`, `TOPIC`, `MODE` avec les modes `i`, `t`, `k`, `o` et `l`.
- Quand le dernier opérateur quitte un salon, un autre membre le devient automatiquement.
- Les commandes arrivées en plusieurs morceaux sont reconstituées avant d'être traitées.
- Un client qui ne lit plus ses messages ne bloque pas les autres.
- Les commandes qu'Irssi envoie tout seul sont prises en charge : `CAP`, `PING`, `PONG`, `WHO`, `NAMES`, `LIST`, `WHOIS`, `NOTICE`.
- Un petit bot intégré répond aux messages privés envoyés à `Bot`.
- Arrêt propre avec Ctrl-C.

## Installation

Il faut un compilateur C++ et `make`, rien d'autre.

```sh
git clone https://github.com/school-42-mvignes/IRC.git
cd IRC
make
```

Le projet compile avec `-Wall -Wextra -Werror -std=c++98`.

## Utilisation

```sh
./ircserv <port> <mot de passe>
```

Le port doit être compris entre 1024 et 65535, et le mot de passe ne peut pas être vide.

```sh
./ircserv 6667 secret
```

### Avec Irssi

```sh
irssi -c 127.0.0.1 -p 6667 -w secret -n alice
```

Puis, dans Irssi :

```
/join #42
bonjour tout le monde
/topic sujet du salon
/mode #42 +k cle
/op bob
/kick bob raison
/msg bob message privé
/msg Bot help
```

### Avec `nc`

```sh
nc -C 127.0.0.1 6667
```

```
PASS secret
NICK alice
USER alice 0 * :Alice
JOIN #42
PRIVMSG #42 :bonjour tout le monde
```

Réponse du serveur à l'inscription :

```
:ircserv 001 alice :Welcome to the IRC Network, alice!alice@host
:ircserv 002 alice :Your host is ircserv, running version 1.0
:ircserv 003 alice :This server was created today
:ircserv 004 alice ircserv 1.0 o itkol
```

## Commandes

### Connexion

| Commande | Rôle |
|---|---|
| `PASS <mot de passe>` | Donne le mot de passe du serveur |
| `NICK <pseudo>` | Choisit ou change le pseudo |
| `USER <utilisateur> 0 * :<nom réel>` | Termine l'inscription |
| `QUIT [:raison]` | Quitte le serveur |

Tant que l'inscription n'est pas terminée, seules `PASS`, `NICK`, `USER`, `CAP` et `QUIT` sont acceptées.

### Salons et messages

| Commande | Rôle |
|---|---|
| `JOIN <#salon>[,#salon] [clé[,clé]]` | Rejoint un ou plusieurs salons, les crée s'ils n'existent pas |
| `PART <#salon>[,#salon] [:raison]` | Quitte un ou plusieurs salons |
| `PRIVMSG <cible>[,<cible>] :<message>` | Message vers un salon ou un utilisateur |
| `NOTICE <cible> :<message>` | Comme `PRIVMSG`, sans réponse d'erreur |
| `TOPIC <#salon> [:<sujet>]` | Affiche ou change le sujet |
| `INVITE <pseudo> <#salon>` | Invite un utilisateur |
| `KICK <#salon> <pseudo>[,<pseudo>] [:raison]` | Expulse un ou plusieurs membres |
| `MODE <#salon> [<modes> [arguments]]` | Affiche ou change les modes du salon |

### Modes de salon

| Mode | Effet | Exemple |
|---|---|---|
| `i` | Salon sur invitation | `MODE #42 +i` |
| `t` | Seuls les opérateurs changent le sujet | `MODE #42 +t` |
| `k` | Salon protégé par une clé | `MODE #42 +k cle` |
| `o` | Donne ou retire le statut d'opérateur | `MODE #42 +o bob` |
| `l` | Limite le nombre de membres | `MODE #42 +l 20` |

Plusieurs modes peuvent être passés d'un coup : `MODE #42 +ikl cle 2`.

### Pour les clients

`CAP`, `PING`, `PONG`, `WHO`, `NAMES`, `LIST` et `WHOIS` répondent ce qu'il faut pour qu'Irssi se connecte et affiche les salons correctement. Elles ne font pas partie de ce que demande le sujet.

### Le bot

Un message privé envoyé à `Bot` reçoit une réponse du serveur lui-même, tant qu'aucun vrai client ne porte ce pseudo :

| Message | Réponse |
|---|---|
| `help` | La liste des commandes du bot |
| `hello` | `Hello <pseudo>!` |
| `ping` | `pong` |
| `time` | L'heure du serveur |
| `channels` | Le nombre de salons ouverts |

## Comment ça marche

Le trajet d'une commande, de la socket à la réponse :

```mermaid
flowchart LR
    poll["Server::run\nboucle poll"] -->|POLLIN sur le serveur| accept["acceptClient"]
    poll -->|POLLIN sur un client| read["readClient\nrecv → tampon d'entrée"]
    read -->|ligne complète| pm["parseMessage\npréfixe, commande, paramètres"]
    pm --> pc["parseCommand\ntable des commandes"]
    pc --> cmd["cmdJoin, cmdMode,\ncmdPrivmsg…"]
    cmd --> send["sendTo\ntampon de sortie"]
    send -.->|au tour suivant| poll
    poll -->|POLLOUT sur un client| flush["flushClient\nsend ← tampon de sortie"]
```

### La boucle principale

`Server::run` tient dans une seule boucle. À chaque tour :

1. Pour chaque client, on demande à `poll` de surveiller la lecture (`POLLIN`), et l'écriture (`POLLOUT`) **seulement** s'il a quelque chose en attente dans son tampon de sortie. Sans cette condition, `poll` reviendrait tout de suite en permanence, puisqu'une socket est presque toujours prête à écrire.
2. `poll` bloque jusqu'à ce qu'il se passe quelque chose.
3. Sur la socket du serveur, une lecture disponible veut dire un nouveau client : `acceptClient`.
4. Sur la socket d'un client, on vide d'abord ce qu'on lui doit (`flushClient`), puis on lit ce qu'il envoie (`readClient`).
5. En fin de tour, les clients marqués « à déconnecter » sont retirés, mais seulement une fois leur tampon de sortie vide, pour qu'ils reçoivent bien leur dernier message (le `ERROR :Closing Link` d'un `QUIT`, par exemple).

Aucun `recv` ni `send` n'est fait en dehors de ce que `poll` a signalé, et toutes les sockets sont non bloquantes.

### La lecture : `readClient`

TCP ne garantit pas qu'une commande arrive en un seul morceau. `readClient` lit jusqu'à 512 octets, les ajoute au tampon d'entrée du client, puis en sort toutes les lignes complètes (terminées par `\n`, avec ou sans `\r`). Ce qui reste après la dernière fin de ligne attend la lecture suivante. C'est ce qui permet de taper `PRIV`, puis `MSG bob :sal`, puis `ut` et la fin de ligne, et que Bob reçoive un seul message.

Une ligne de plus de 512 octets, ou un tampon qui dépasse cette taille sans aucune fin de ligne, coupe la connexion : un client ne peut pas faire grossir la mémoire du serveur en envoyant des données sans fin.

### L'envoi : `sendTo` et `flushClient`

Aucune commande n'écrit directement sur une socket. `sendTo` ajoute la ligne au tampon de sortie du client, et c'est `flushClient`, appelé par la boucle quand `poll` annonce que la socket est prête, qui fait le `send`. Si le noyau n'accepte qu'une partie des données, seule cette partie est retirée du tampon et le reste partira au tour suivant.

Un client lent ne bloque donc jamais les autres. Son tampon grossit simplement, jusqu'à une limite de 16 Mo : au-delà, il est déconnecté.

### Le parsing : `parseMessage` et `parseCommand`

`parseMessage` découpe une ligne en trois parties, selon le format IRC : un préfixe optionnel (`:quelquechose`), la commande, mise en majuscules pour que `privmsg` et `PRIVMSG` soient équivalents, et les paramètres. Un paramètre qui commence par `:` prend tout le reste de la ligne, espaces compris : c'est ce qui permet d'écrire un message ou un sujet en plusieurs mots.

`parseCommand` cherche ensuite la commande dans une table qui associe chaque nom à sa fonction. Une commande absente de la table reçoit l'erreur 421, et une commande envoyée avant la fin de l'inscription reçoit l'erreur 451. Ajouter une commande revient à écrire sa fonction et à ajouter une ligne dans la table.

## Ma contribution

Nous étions trois sur ce projet, et nous avons beaucoup travaillé ensemble, souvent à plusieurs sur le même poste. Les commits ont été poussés depuis les comptes de Steven et de Maxime : aucun ne porte mon nom comme auteur, et l'auteur d'un commit ne dit pas qui a réellement écrit le code qu'il contient.

Les parties sur lesquelles j'ai travaillé :

1. **le parsing des commandes** (`parseMessage`, `parseCommand`) ;
2. **le serveur et sa boucle principale** (`Server::init`, `Server::acceptClient`, `Server::run`) ;
3. **les fonctions de lecture et d'envoi** (`Server::readClient`, `Server::flushClient`).

Dans ce dépôt, les 21 commits qui touchent à ces fonctions portent la ligne `Co-authored-by` à mon nom. Rien d'autre n'a été modifié dans l'historique : les auteurs, les dates, les messages et le contenu des commits de mes coéquipiers sont ceux du dépôt d'origine.

Cette liste reste en dessous de la réalité. J'ai travaillé sur plus de choses que ce que montrent ces commits, y compris dans les parties de Steven et de Maxime, et eux dans les miennes. C'est difficile à répartir précisément, justement parce que l'essentiel s'est fait à trois devant le même écran.

## L'équipe

- **Steven Feijoeiro** (`sfeijoei`) : d'après l'historique, l'architecture de départ, l'authentification, `NICK`, `PRIVMSG`, la gestion des signaux, la compatibilité avec Irssi et le bot.
- **Maxime Cote** (`maxcote`) : d'après l'historique, la classe `Channel` et les commandes de salon (`JOIN`, `KICK`, `MODE`), ainsi que les codes de retour.
- **Matthieu Vignes** (`mvignes`) : voir [Ma contribution](#ma-contribution).

Cette répartition suit les commits, avec la même réserve que plus haut : chacun a travaillé dans les parties des autres.

Le dépôt d'origine du projet est celui de Steven (`StevenF15/HierCe`, privé).

## Ce que j'ai vérifié

Tests refaits sur le code de ce dépôt, le serveur tournant sous valgrind :

| Test | Résultat |
|---|---|
| Compilation avec `-Wall -Wextra -Werror -std=c++98` | aucun avertissement |
| Mauvais arguments (aucun, port 80, port `abc`, mot de passe vide) | message d'erreur, code 1 |
| Inscription `PASS` / `NICK` / `USER` | réponses 001 à 004 |
| Mauvais mot de passe | 464, puis déconnexion |
| Commande avant la fin de l'inscription | 451 |
| Pseudo déjà pris | 433 |
| Commande inconnue | 421 |
| Message vers un salon, message privé | reçus par les bons clients |
| `TOPIC` avec `+t` par un non-opérateur | 482 |
| `MODE` par un non-opérateur | 482 |
| `MODE +ikl cle 2`, puis `JOIN` d'un troisième client | 471, salon plein |
| `INVITE`, `MODE +o`, `KICK` | appliqués et annoncés aux membres |
| Commande envoyée en trois morceaux | reconstituée, un seul message reçu |
| Commande en minuscules, terminée par `\n` seul | acceptée |
| 5000 octets sans fin de ligne | connexion coupée |
| Client qui ferme sa connexion sans `QUIT` | les autres membres reçoivent son `QUIT` |
| 200 clients dans un même salon | les 200 reçoivent le message |
| Un client qui ne lit plus, inondé de messages | le serveur continue de répondre aux autres |
| Départ des opérateurs l'un après l'autre | le membre suivant devient opérateur |
| Ctrl-C sous valgrind, après tous ces tests | aucune fuite, aucun descripteur resté ouvert |
| Deux clients Irssi 1.4.3 | connexion, salons, sujet, modes et expulsion, comme dans la démonstration |

## Défauts connus

- **Tous les clients ont le même hôte.** Le serveur écrit `pseudo!utilisateur@host` pour tout le monde, au lieu de l'adresse réelle du client.
- **Pas de détection des clients muets.** `poll` attend sans limite de temps et le serveur n'envoie jamais de `PING` : un client qui disparaît sans fermer sa connexion, ou qui se connecte sans jamais s'inscrire, garde sa place indéfiniment.
- **Sur un salon à la fois plein et sur invitation**, le refus annoncé est celui de la limite (471) : le client ne sait pas qu'il lui faut aussi une invitation.
- **Le serveur écrit une ligne par commande reçue** sur sa sortie standard, sans option pour le faire taire : 1 660 lignes pour ma série de tests.
- **La réponse 003 est figée** : « This server was created today », quelle que soit la date de démarrage.
- **Le bot répond en anglais et ne connaît que cinq mots**, en message privé uniquement.
- **Le dossier `objects/` n'était pas ignoré par git** ; je l'ai ajouté au `.gitignore` en même temps que ce README.

## Structure du projet

```
IRC/
├── Makefile
├── README.md             ce fichier
├── README.en.md          README d'origine, référence détaillée des commandes
├── assets/               démonstration du README
├── main.cpp              vérification des arguments, lancement du serveur
├── includes/
│   ├── Server.hpp
│   ├── Client.hpp
│   ├── Channel.hpp
│   └── Command.hpp       prototypes des commandes et des fonctions utilitaires
└── src/
    ├── Server.cpp        socket d'écoute, boucle poll, lecture, envoi, clients et salons
    ├── Client.cpp        état d'un client et ses deux tampons
    ├── Channel.cpp       membres, opérateurs, invités et modes d'un salon
    ├── Parsemessage.cpp  parseMessage, parseCommand, et les commandes pour Irssi
    ├── CmdAuth.cpp       PASS, USER
    ├── CmdNick.cpp       NICK
    ├── CmdJoin.cpp       JOIN
    ├── CmdPart.cpp       PART
    ├── CmdPrivmsg.cpp    PRIVMSG et le bot
    ├── CmdTopic.cpp      TOPIC
    ├── CmdInvite.cpp     INVITE
    ├── CmdKick.cpp       KICK
    ├── CmdMode.cpp       MODE
    ├── CmdReturn.cpp     codes de retour numériques
    └── CmdUtils.cpp      fonctions partagées par les commandes
```

## Ressources

- [RFC 1459, Internet Relay Chat Protocol](https://www.rfc-editor.org/rfc/rfc1459)
- [RFC 2812, Internet Relay Chat: Client Protocol](https://www.rfc-editor.org/rfc/rfc2812)
- [Documentation d'Irssi](https://irssi.org/documentation/)
- [Beej's Guide to Network Programming](https://beej.us/guide/bgnet/)

L'usage de l'IA sur le projet est décrit par l'équipe dans la section « AI Usage » de [`README.en.md`](README.en.md).

## Auteurs

Steven Feijoeiro (`sfeijoei`), Maxime Cote (`maxcote`) et Matthieu Vignes (`mvignes`), étudiants à l'École 42 Paris.
