🎮 Hangman Game in C
📌 Project Overview

This is a console-based Hangman game developed in C, focusing on clean logic, user experience, and safe file handling.
The game loads words dynamically from a file, supports multiple difficulty levels, tracks used letters, and provides hints and explanations to help users learn while playing.

This project demonstrates real-world C programming practices rather than a basic demo.

✨ Key Features

📂 Safe File Handling (fgets-based parsing)
Words are loaded from an external file using fgets and tokenization to avoid data mismatch issues.

🎯 Difficulty Levels

Easy: First & last letters revealed

Medium: First letter revealed

Hard: No letters revealed

🧠 Category & Hint System
Each word belongs to a category and includes a helpful hint.

📝 Word Explanation
After win or loss, the meaning/explanation of the word is displayed.

🔁 Play Again Option
Users can replay the game without restarting the program.

⏱️ Time Tracking
Displays the total time taken to complete each round.

🔤 Used Letters Panel
Shows all previously guessed letters to prevent repetition.

🖥️ Cross-Platform Support
Works on Windows, Linux, and macOS terminals.

🛠️ Technologies Used

Language: C

Core Concepts:

File Handling (fgets)

Pointers

Arrays & Strings

Functions

Loops & Conditional Statements

Switch–Case

Time handling (time.h)

📁 Project Structure
hangman-game-c/
│
├── hangman.c      // Main game source code
├── words.txt      // Words database (WORD | CATEGORY | HINT | EXPLANATION)
└── README.md      // Project documentation

▶️ How to Run the Project
1️⃣ Compile the program
gcc hangman.c -o hangman

2️⃣ Run the executable
./hangman


Make sure words.txt is in the same directory as hangman.c.

📄 words.txt Format

Each line in words.txt must strictly follow this format:

WORD | CATEGORY | HINT | EXPLANATION

Example:
LOGIN | Authentication | Used to access a system | Login allows users to access a system using credentials.


⚠️ Every line must contain all four fields to ensure correct parsing.

🎯 Learning Outcomes

Practical understanding of safe file parsing in C

Experience with game logic and state management

Improved skills in debugging real-world issues

Better grasp of structured and modular programming

Exposure to UX considerations in console applications

🚀 Future Enhancements

Web-based Hangman using Python & Streamlit

Graphical user interface

Score tracking and leaderboard

👩‍💻 Author

Divya Yadav
Computer Science Engineering Student
Learning C & Python
Open to internships and learning opportunities 🌱