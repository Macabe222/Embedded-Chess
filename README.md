# Embedded Chess

<img width="5712" height="4284" alt="IMG_3964" src="https://github.com/user-attachments/assets/073097c7-1119-47a4-8683-effb9aeb6fee" />

# How It Works

A Hall effect sensor under each square reads digital low when a piece with a magnet is placed above it. These readings are stored 
in 8 daisy-chained shift registers, one for each rank of the chess board. Every 10 ms the values stored in the shift register are shifted
into the microcontroller and interpreted into piece movements in a custom C++ program. These movements are checked for illegal moves, 
checkmates, and stalemates. On an illegal move, the position is frozen at the most recent legal move and waits for the 
move to be undone then allowing for the game to continue.

# Diagrams

<img width="922" height="452" alt="chess_block_diagram" src="https://github.com/user-attachments/assets/500867e0-09f5-4117-afd4-d56d1f7ee5d2" />


<img width="1320" height="1082" alt="Hall_shift_connection" src="https://github.com/user-attachments/assets/5d0f1fcd-c026-4c03-bdcd-0bfb9a9ed230" />


# Part List

- 64 omnipolar Hall effect sensors (DRV5033AJQLPGM)
- 64 0.1 microfarad capacitors (C320C104K5R5TA)
- 8 8-bit parallel in serial out shift registers (CD74HC165E)
- 32 0.250"D X 0.063"THICK magnets
- Wire
- Solder
- Breadboard
- Arduino ATMega2560
- 2 LEDs, green and red
- 1 button
- 1 16x2 LCD display
- 1 Passive buzzer
