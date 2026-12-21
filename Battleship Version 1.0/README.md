# Battleship OOP

CSC17a Project 2 - Xavier McCleod, instructor Dr. Mark Lehr.

An object-oriented version of the Project 1 Battleship game. A human plays against an Easy (random) or Hard (hunt-and-target) computer on a 10x10 board.

## Build and run

    g++ -std=c++11 -Wall -Wextra -o battleship *.cpp
    ./battleship

With Visual Studio (Developer Command Prompt):

    cl /EHsc /Fe:battleship.exe *.cpp

Every `.cpp` file must be compiled together (compiling `main.cpp` alone gives LNK2019 errors).

## Commands while playing

Type a coordinate such as `B7`, or one letter: `S` save, `L` load, `H` high scores, `R` recap of the last shots, `F` enemy ships still afloat, `Q` quit.

## Files created at run time

`battleship2.sav` (saved game) and `records2.dat` (win/loss records). Both are binary files; the names differ from Project 1 so the old files are never read by mistake.

## Class design

- `Player` (abstract base) -> `HumanPlayer`, and `ComputerPlayer` (base) -> `HuntingComputer` (derived)
- `Serializable` (abstract interface) implemented by `Player`, `Ship`, `Fleet`, `Board`
- `Game` owns two `Player*` and drives the match through virtual functions
- `Coord`, `Ship`, `Fleet`, `Board`, `Move`, `Record`, `RecordFile`, `Screen`
- Templates: `Grid<T>`, `BinFile<T>`, `Tally<T>`, `clampTo`, `maxOf`
- Exceptions: `GameError` -> `InputError`, `FileError`, `EndOfInput`

See `docs/uml_class_diagram.png` for the UML diagram and `docs/flowcharts/flowcharts.pdf` for the procedural flowcharts. Run `doxygen Doxyfile` (Doxygen and Graphviz installed) to generate the HTML documentation in `docs/doxygen/html`.

