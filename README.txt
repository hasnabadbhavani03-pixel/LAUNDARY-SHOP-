LAUNDRY SHOP TOKEN TRACKER
PPS HACKATHON | A.Y. 2026-27

FEATURES
- Generates a unique token number for each order (starting at 1001).
- Stores customer name and number of clothes.
- Calculates bill at Rs. 10 per cloth.
- Tracks status: Received, Washing, Ready, Delivered.
- Lists orders that are Ready and not yet collected.

REQUIREMENTS
- GCC compiler (MinGW-w64 on Windows, or GCC on Linux/macOS).
- Code::Blocks IDE (optional).

RUN IN CODE::BLOCKS (WINDOWS)
1. Extract this ZIP file.
2. Open Code::Blocks.
3. Select File > New > Project > Console application > Go.
4. Choose C as the language, give the project a name, and finish.
5. Open the project's main.c and replace its contents with the main.c file included in this ZIP.
6. Select Build > Build and Run (or press F9).
7. Use the menu in the console window.

RUN FROM COMMAND PROMPT (IF GCC IS INSTALLED)
1. Open Command Prompt in the extracted folder.
2. Compile:
   gcc Laundry_Shop_Token_Tracker.c -o laundry_tracker
3. Run:
   laundry_tracker.exe

PRICE
The current price is Rs. 10 per cloth. To change it, edit PRICE_PER_CLOTH near the top of the C source file.

NOTE
Orders are stored in memory while the program is running. They are cleared when you exit.
