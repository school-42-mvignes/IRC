#!/bin/bash
# Test "^Z + flood" pour ft_irc
# Usage: ./test_suspend.sh [port] [pass] [nb_messages]
# Defaut: port 1234, pass cc, 200000 messages

HOST=127.0.0.1
PORT=${1:-1234}
PASS=${2:-cc}
N=${3:-200000}
TMP=$(mktemp -d)
VPID=""

cleanup()
{
	[ -n "$VPID" ] && kill -CONT "$VPID" 2>/dev/null
	exec 3>&- 2>/dev/null
	[ -n "$VPID" ] && kill "$VPID" 2>/dev/null
	rm -rf "$TMP"
}
trap cleanup EXIT

SRV=$(pgrep -x ircserv | head -n1)
rss()
{
	if [ -n "$SRV" ]; then
		ps -o rss= -p "$SRV" | awk '{printf "%.1f Mo", $1/1024}'
	else
		echo "n/a (ircserv introuvable)"
	fi
}

echo "== Config: $HOST:$PORT pass=$PASS messages=$N"
echo "== RAM serveur au depart : $(rss)"

# 1. Client "victim" : se connecte, join #t, puis est suspendu (equivalent du ^Z)
mkfifo "$TMP/in"
nc "$HOST" "$PORT" < "$TMP/in" > "$TMP/victim.out" &
VPID=$!
exec 3> "$TMP/in"
printf 'PASS %s\r\nNICK victim\r\nUSER victim 0 * :victim\r\nJOIN #t\r\n' "$PASS" >&3
sleep 1

if ! grep -q "366" "$TMP/victim.out"; then
	echo "!! victim n'a pas pu rejoindre #t (mauvais port/pass ?)"
	exit 1
fi
kill -STOP "$VPID"
echo "== victim suspendu (SIGSTOP, comme ^Z)"

# 2. Flood depuis un autre client
echo "== flood de $N messages sur #t..."
START=$(date +%s)
{
	printf 'PASS %s\r\nNICK flood\r\nUSER flood 0 * :flood\r\nJOIN #t\r\n' "$PASS"
	yes 'PRIVMSG #t :flood' | head -n "$N" | sed 's/$/\r/'
	sleep 2
} | timeout 120 nc "$HOST" "$PORT" > /dev/null
echo "== flood termine en $(( $(date +%s) - START ))s"
echo "== RAM serveur apres flood : $(rss)"

# 3. Le serveur repond-il encore ?
PROBE=$(printf 'PASS %s\r\nNICK probe\r\nUSER probe 0 * :probe\r\nPING ok\r\n' "$PASS" \
	| (cat; sleep 1) | timeout 5 nc "$HOST" "$PORT" | grep -c PONG)
if [ "$PROBE" -ge 1 ]; then
	echo "OK  : le serveur repond toujours a un nouveau client"
else
	echo "KO  : le serveur ne repond plus !"
fi

# 4. Reveil du client suspendu
kill -CONT "$VPID"
echo "== victim reveille (SIGCONT, comme fg), attente 3s..."
sleep 3

GOT=$(grep -c "PRIVMSG #t :flood" "$TMP/victim.out")
echo "== victim a recu $GOT / $N messages"
if [ "$GOT" -eq "$N" ]; then
	echo "OK  : tous les messages stockes ont ete delivres"
else
	echo "KO  : messages manquants (client deconnecte par la limite de sendq ?)"
fi
if kill -0 "$VPID" 2>/dev/null; then
	echo "OK  : victim toujours connecte"
else
	echo "INFO: victim deconnecte par le serveur"
fi
echo "== RAM serveur a la fin : $(rss)"