# Basketball Scoreboard

## Interactive Basketball Scoreboard built with Qt Widget

This project is a desktop scoreboard for basketball games. 
It allows you to track scores, fouls, quarters, shot clock, and timeouts, with audio cues for buzzer events.
It can also edit team names.

## Features
- Add/Subtract score for both teams
- Add/Subtract fouls, timeouts and quarter
- Edit name of both teams
- Edit shot clock and game clock

## Scoreboard Controls

### Away Team Score
- `1` : +1 point
- `2` : +2 points
- `3` : +3 points
- `4` : -1 point

### Home Team Score
- `Q` : +1 point
- `W` : +2 points
- `E` : +3 points
- `R` : -1 point

### Reset Scores
- `Tab` : Reset both team scores and set quarter to 1

### Game Clock
- `A` : Start timer
- `S` : Stop timer
- `G` : Reset time
- `,` : Add 1 minute
- `.` : Subtract 1 minute
- `;` : Add 1 second
- `'` : Subtract 1 second

### Shot Clock
- `D` : Reset shot clock to 24
- `F` : Offensive rebound (set shot clock to 14)

### Quarters
- `Up Arrow` : Next quarter
- `Down Arrow` : Previous quarter

### Fouls
- `Z` / `X` : Increase / decrease away team fouls
- `C` / `V` : Increase / decrease home team fouls
- `B` : Reset all fouls

### Timeouts
- `9` / `0` : Decrease / increase away timeouts
- `O` / `P` : Decrease / increase home timeouts

### Manual Buzzer
- `` ` `` (backtick) : Play buzzer

![ScoreBoard Demo](assets/scoreboardAnimation.gif)

## How to run this project
- Clone repository
- Install [Qt](https://www.qt.io/download-dev)
- Open project in Qt Creator
- Build and run by clicking the run button in Qt Creator

## Future improvements
- Make it an executable file
