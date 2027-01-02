# Once Upon a Melody

*Some melodies never truly end. They simply wait for someone to play them again.*

## About the Game

**Once Upon a Melody** is an educational musical adventure game developed in C++, combining storytelling, classical music, music theory, and interactive instrument-playing experiences.

The game aims to provide an engaging environment where players can discover classical music, learn fundamental musical concepts, and develop their musical skills through interactive challenges.

## Story

In the small coastal town of **Evernote Bay**, music was once at the heart of the community. However, over the years, its beloved annual music festival gradually faded into memory.

After inheriting **Bohemian Nocturne**, a music shop once owned by their grandfather Arthur, the protagonist discovers an unfinished musical arrangement that holds the key to restoring the town's musical heritage.

Inspired by Franz Liszt's *Liebestraum No. 3*, the player embarks on a journey through four instruments, recovering musical fragments and completing Arthur's unfinished dream.

## Planned Features

### Musical Instruments

The game will feature four playable instruments, each introducing distinct musical challenges and gameplay mechanics.

| Instrument | Chapter |
|---|---|
| Piano | Echo of the Notes |
| Violin | Strings of Memory |
| Harp | Threads of Harmony |
| Flute | A Breath of Dreams |

### Gameplay

- Three difficulty levels for each instrument.
- Interactive instrument simulations.
- Musical staff and note representation.
- Note recognition and musical memory challenges.
- Instrument-specific sound playback.
- Progressive difficulty and chapter unlocking.
- Performance evaluation and scoring.
- An introductory music theory section.
- Narrative-driven progression.
- Player progress management.
- A final musical performance.

The musical challenges will be based on selected fragments of Franz Liszt's *Liebestraum No. 3*.

## Development Status

All four instruments are playable, each with three difficulty levels.

- [x] Game concept and storyline.
- [x] Definition of the main gameplay mechanics.
- [x] Selection of the musical composition.
- [x] Repository initialization.
- [x] Development environment configuration.
- [x] SFML 3.1.0 integration.
- [x] Successful initial build on Windows.
- [x] Successful execution of the initial template test.
- [x] Object-oriented game architecture.
- [x] Graphical user interface: musical staff, playable keyboard, result screen.
- [x] Audio playback system.
- [x] Instrument-specific gameplay.
  - [x] Piano: Easy transposed to C major, Medium and Hard in the original key.
  - [x] Violin: four strings with three finger positions each, Shift lowers a note to its flat.
  - [x] Harp: fourteen strings and seven pedals that change a note on every string at once.
  - [x] Flute: fingerings with six holes, half-closed holes for the flats, Shift plays an octave higher.
- [ ] Level progression and scoring system.
  - [x] Star rating based on accuracy and rhythm.
  - [x] Note names on the staff and on the keys, for players who do not read music.
  - [ ] Chapter unlocking.
- [ ] Save and load functionality.
- [ ] Final integration and testing.

## Technologies and Tools

| Technology | Purpose |
|---|---|
| C++23 | Core application development and object-oriented programming |
| SFML 3.1.0 | Graphics, window management, input events, and audio |
| CMake | Build configuration and dependency management |
| MSVC | C++ compiler used for Windows development |
| CTest | Automated testing |
| Git | Version control |
| GitHub | Source code hosting and collaboration |
| GitHub Actions | Continuous integration |
| Visual Studio Code | Development environment |

SFML is integrated through CMake's `FetchContent` module, allowing the required dependencies to be downloaded automatically during project configuration.

## Project Structure

The project follows the architecture provided by the Marius MC Object-Oriented Programming template.

| Directory / File | Description |
|---|---|
| `app/` | Application entry point and user interaction |
| `include/` | Public library interface |
| `src/` | Core library implementation |
| `src/internal/` | Internal implementation details |
| `assets/` | Audio, graphical, and musical resources |
| `tests/` | Automated tests |
| `ext/` | External dependencies included locally |
| `cmake/` | Auxiliary CMake configuration modules |
| `scripts/` | Build, testing, and verification scripts |
| `.github/` | GitHub Actions workflows |
| `.internal/` | Template documentation |
| `CMakeLists.txt` | Main build configuration |
| `tastatura.txt` | Sample standard input data |
| `README.md` | Project documentation |

The project is organized into three main deliverables:

- Application executable: `melody_main`
- Static library: `melody`
- Public library interface: `include/`

## Getting Started

### Prerequisites

- A C++23-compatible compiler
- CMake 3.28 or later
- Git
- An internet connection for the initial dependency download

For Windows development, the project has been configured and tested using:

- Visual Studio Build Tools 2026
- MSVC 19.51.36248 (x64)
- Windows SDK
- CMake 4.3.1
- Visual Studio Code

### 1. Clone the Repository

```bash
git clone https://github.com/biancanan/Once-Upon-A-Melody.git
cd Once-Upon-A-Melody
```

### 2. Configure the Development Environment on Windows

Open **x64 Native Tools Command Prompt for VS 2026**.

Navigate to the project directory and launch Visual Studio Code:

```cmd
cd /d "PATH_TO_PROJECT"
code .
```

Replace `PATH_TO_PROJECT` with the actual location of the cloned repository.

This ensures that Visual Studio Code inherits the environment variables required by MSVC and CMake.

Verify the available tools:

```powershell
cl
cmake --version
```

### 3. Configure the Project

```powershell
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
```

CMake generates the build files and automatically retrieves SFML 3.1.0 and its dependencies.

For multi-configuration generators such as Visual Studio, the active build configuration is selected during the build step.

### 4. Build the Project

```powershell
cmake --build build --config Debug --parallel 6
```

This command builds the application, the static library, the external dependencies, and the test executable.

### 5. Run the Tests

```powershell
ctest --test-dir build -C Debug --output-on-failure
```

Tests are designed to validate the core application logic through the public library interface, without relying on interactive input or absolute file paths.

### 6. Run the Application

On Windows, using the Visual Studio generator:

```powershell
.\build\Debug\melody_main.exe
```

### 7. Install the Application (Optional)

```powershell
cmake --install build --config Debug --prefix install_dir
```

Run the installed application on Windows:

```powershell
.\install_dir\bin\melody_main.exe
```

The `build/` and `install_dir/` directories are excluded from version control because they contain generated files.

## Memory Management and Testing

The project provides support for memory-related diagnostics through AddressSanitizer and the testing infrastructure inherited from the original template.

To configure a build with AddressSanitizer:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug -DUSE_ASAN=ON
```

AddressSanitizer availability depends on the operating system and compiler.

On compatible Linux environments, Valgrind checks can be performed using:

```bash
./scripts/run_valgrind.sh
```

These tools help identify memory leaks, invalid memory accesses, and other memory management issues.

## Continuous Integration

The project uses GitHub Actions to automate build, testing, and code verification workflows.

The main workflow is located at:

`.github/workflows/cmake.yml`

The configured targets are:

- Application executable: `melody_main`
- Test executable: `melody_test`

CI builds and tests the project on Windows, Ubuntu and macOS, and runs Cppcheck, Clang-Tidy, AddressSanitizer and Valgrind on every push.

---

## Object-Oriented Programming Course Requirements

This project is developed as part of the Object-Oriented Programming course at the Faculty of Mathematics and Computer Science, University of Bucharest.

**Laboratory requirements:** [Ionnier/poo](https://github.com/Ionnier/poo)

**Base template and assignments:** [mcmarius/oop-template](https://github.com/mcmarius/oop-template) by Marius MC

### General Requirements

- No unnecessary or meaningless code.
- No unjustified code duplication.
- No global variables.
- No public data members.
- No hardcoded application data.
- Data must be loaded from multiple external files, network sources, or databases using external libraries.
- At least two additional external libraries besides those used for data storage, subject to confirmation of the course requirement.
- Clear separation between the application, library implementation, and public library interface.
- Preserve `AGENTS.md` and `.internal/` throughout the semester.
- Generated code alone does not satisfy a course requirement.
- All submitted code must be understood and maintainable.

## Assignment 0

- [x] Project name.
- [x] Short description of the proposed application and its intended functionality.

## Assignment 1

### Requirements

- [x] Define at least 3–4 classes using composition with custom classes. Inheritance does not count towards this requirement.
- [x] Parameterized constructors for every class.
- [x] Implement a copy constructor, copy assignment operator (`operator=`), and destructor for the same class.
- [x] Implement `operator<<` for all classes using `std::ostream` and composition of stream insertion calls.
- [x] Use `const` and private member functions wherever appropriate.
- [x] Implement at least three meaningful, non-trivial public member functions specific to the project, including at least one or two more complex functions.
  - Simple input/output operations or adding and removing elements from a container are not sufficient.
- [x] Provide meaningful usage scenarios for the implemented classes.
  - Create objects and call all public member functions in `main`.
  - Include sufficient sample standard input data in `tastatura.txt`, where applicable.
  - Store application data in separate files.
- [ ] Reach the required 52–60% threshold for original C++ code, excluding tests and following the course-specific calculation method rather than GitHub language statistics.
- [x] Properly configured `.gitattributes`.
- [x] Git version tag, such as `v0.1`.
- [x] Fully functional continuous integration checks.
- [ ] Code review #1 for two projects.

## Assignment 2

### Requirements

- [x] Separate class declarations and implementations into `.h`/`.hpp` and `.cpp` files.
- [x] Implement a custom inheritance hierarchy containing at least one base class and three derived classes sharing the same base class.
  - `Instrument` is the abstract base of `Piano`, `Violin`, `Harp` and `Flute`. In `app/`, `InstrumentView` and `InstrumentFactory` are the bases of the matching views and factories.
  - [x] Virtual or pure virtual functions invoked through base-class pointers from a class containing a base-class pointer member.
    - `Challenge::press` reaches `keyFor` and `shiftOffset` through `std::unique_ptr<Instrument>`.
  - [x] At least one meaningful virtual function specific to the application, excluding basic input/output and library rendering functions.
    - `Instrument::keyFor` turns a computer key into the note this instrument plays; `Instrument::shiftOffset` decides what Shift means on it.
  - [x] Virtual constructors through the `clone()` mechanism.
    - `Instrument::clone`, used when a `Challenge` is created or copied.
  - [x] Virtual printing with a non-virtual interface.
    - `operator<<` calls `Instrument::print`, which calls the private virtual `printDetails`. The game prints this report when a level is finished.
  - [x] Invoke base-class constructors from derived-class constructors.
- [x] Implement a class containing a pointer to the base class.
  - `Challenge` owns the instrument being played.
  - [x] Correct copy construction and copy assignment using the copy-and-swap idiom.
    - `Challenge::operator=` and `Challenge::swap`.
  - [x] Meaningful downcasting using `dynamic_cast` or `std::dynamic_pointer_cast`.
    - In `app/main.cpp`: only the harp has pedals, so a click moves one only if the current instrument is a `Harp`.
  - [x] Smart pointers, where appropriate (recommended, optional).
- [x] Implement a custom exception hierarchy derived from `std::exception` or one of its derived classes.
  - `MelodyError` derives from `std::runtime_error`.
  - [x] At least three exception classes representing distinct error categories.
    - `DataFileError`, `NoteRangeError` and `UnknownNameError`.
  - [x] Meaningful use of `throw`, `try`, and `catch`.
    - Thrown in `src/DataLoader.cpp` and `src/Note.cpp`, caught in `app/main.cpp`.
  - [x] The exception hierarchy must be independent of the main inheritance hierarchy.
- [x] Static member functions and data members.
  - `Note::keyLabel`, `InstrumentView::flashColor` and `Note::SEMITONES_IN_OCTAVE`.
- [x] Standard Template Library (STL).
- [x] Appropriate use of `const`.
- [x] High-level member functions, minimizing unnecessary getters and setters.
- [ ] Reach the required 75–78% threshold for original C++ code, excluding tests and following the course-specific calculation method.
- [x] Create a separate commit introducing a new fourth derived class, in addition to the three existing derived classes, without modifying the remaining code.
  - `Flute`, added in commit `0e02e1a`.
  - The new derived class must not be a previously deleted class.
  - The new class must be meaningfully integrated into the application.
- [x] Git version tag on the commit satisfying all requirements, such as `v0.2`.
- [ ] Code review #2 for two projects.

## Assignment 3

### Requirements

- [ ] Implement two meaningful design patterns.
- [ ] Implement a meaningful class template with at least two instantiations.
- [ ] Preferably, implement a meaningful function template with at least two instantiations.
- [ ] Reach the required 80–90% threshold for original C++ code, excluding tests and following the course-specific calculation method.
- [ ] Git version tag on the commit satisfying all requirements, such as `v0.3` or `v1.0`.
- [ ] Code review #3 for two projects.

---

## License

This project is licensed under the [GNU Affero General Public License v3.0](LICENSE).

The original [OOP template](https://github.com/mcmarius/oop-template) is licensed under the [Unlicense](LICENSE.template).

External libraries and musical assets are subject to their respective licenses.

## References and Resources

### Development

- [Marius MC — OOP Template](https://github.com/mcmarius/oop-template)
- [OOP Template — SFML 3 Branch](https://github.com/mcmarius/oop-template/tree/sfml3)
- [SFML Official Website](https://www.sfml-dev.org/)
- [SFML 3.1.0 Source Code](https://github.com/SFML/SFML/tree/3.1.0)
- [nlohmann/json](https://github.com/nlohmann/json)
  - Version: [v3.12.0](https://github.com/nlohmann/json/releases/tag/v3.12.0) (MIT)
- [CMake Documentation](https://cmake.org/documentation/)
- [Git Documentation](https://git-scm.com/doc)
- [Microsoft C++ Documentation](https://learn.microsoft.com/en-us/cpp/)

### Fonts

- [IM Fell English SC](https://fonts.google.com/specimen/IM+Fell+English+SC) — Igino Marini
  - License: [SIL Open Font License 1.1](https://openfontlicense.org/) ([`IMFellEnglish-OFL.txt`](assets/fonts/IMFellEnglish-OFL.txt))
- [EB Garamond](https://fonts.google.com/specimen/EB+Garamond) — The EB Garamond Project Authors
  - License: [SIL Open Font License 1.1](https://openfontlicense.org/) ([`EBGaramond-OFL.txt`](assets/fonts/EBGaramond-OFL.txt))
- [Noto Music](https://fonts.google.com/noto/specimen/Noto+Music) — The Noto Project Authors
  - License: [SIL Open Font License 1.1](https://openfontlicense.org/) ([`NotoMusic-OFL.txt`](assets/fonts/NotoMusic-OFL.txt))


### Musical Inspiration

- Franz Liszt — *Liebestraum No. 3 in A-flat major*, S.541/3.
- [IMSLP — Liebesträume, S.541](https://imslp.org/wiki/Liebestr%C3%A4ume%2C_S.541_(Liszt%2C_Franz))

## Acknowledgements

Developed as an Object-Oriented Programming course project at the University of Bucharest, combining software engineering, classical music, and interactive learning.
