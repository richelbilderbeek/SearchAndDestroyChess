#!/bin/bash
#
# Start the game, close its window as a user would do,
# and check that the game then stops normally.
#
# Usage, for example without a screen:
#
#   xvfb-run ./scripts/start_and_close_game.sh ./searchanddestroychess "Search And Destroy Chess"

game="$1"
window_title="$2"

if [ $# -ne 2 ]
then
  echo "Usage: $0 [game] [window title]"
  exit 42
fi

openbox &
window_manager=$!
trap 'kill "${window_manager}"' EXIT

# A game that starts before the window manager is ready, is not in its list
for _ in $(seq 1 30)
do
  wmctrl -m > /dev/null 2>&1 && break
  sleep 1
done

QT_QPA_PLATFORM=xcb "${game}" &
game_process=$!

for _ in $(seq 1 30)
do
  sleep 1
  if wmctrl -F -c "${window_title}"
  then
    timeout 30 tail --pid="${game_process}" -f /dev/null || exit 1
    wait "${game_process}"
    exit $?
  fi
done

echo "No window with title '${window_title}' found"
kill "${game_process}"
exit 1
