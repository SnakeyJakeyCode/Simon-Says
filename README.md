# Simon Says on a custom ESP32 PCB with enclosure

A four button memory game with a OLED score display screen, initally made in wokwi, to breadboard then a custom pcb and a 3D printed Enclosure

## Insert Image of Final JLC PCB and housing

## Wokwi Prototype 
<img width="350" alt="image" src="https://github.com/user-attachments/assets/bfe77c60-c31e-4909-b3c2-85f86c428325" />

## insert image of ki cad footprints
<img width="500" alt="image" src="https://github.com/user-attachments/assets/d6939a39-46cb-452e-8f2e-62838a272233" />

## image of schematic
<img width="500" alt="image" src="https://github.com/user-attachments/assets/0cf5d002-03f1-47eb-9b47-cd6641fb7ede" />

## Housing made in OnShape
<img width="443" height="279" alt="image" src="https://github.com/user-attachments/assets/ad62e5bd-37c2-453a-aed8-caafe4c16f4c" />



## why i did it
So, i wanted to learn about PCB making and a little project for CAD, as well as some more programming

so i made simon says, starting as initally a online wokwi prototype, then to breadboard, then finally to pcb and a enclosure for the pcb 

## repository layout
- `src/main.cpp`: game logic (PlatformIO, Arduino framework)
- `hardware/`: KiCad schematic, PCB and custom ESP32 symbol/footprint
- `enclosure/`: STL files for the base and top plate
- `docs/`: schematic PDF and photos 


## design choices:
i wanted to be able to have my esp32 be removable cause i want to use it on other projects, as well as saving cost by not having a dedicated chip on the pcb. So i went with headers that i can slot the esp32 in

also using a 0.96 oled screen i made the headers at the bottom so in the code it has a setRotaion which flips the image 180 so it faces the correcton direction for the user

## problems i faced:
KiCad: didn't have my 30 pin ESP32 so i had to add my own schematic piece by finding the datsheet for the pinout, made a custom footprint for it as well


siwtch deboucning, i would press a button and then it would sometimes think a press occured using my knowledge of electrical compoents i figured it probelbly swtich boucnig so i had to modify the code to account for that by adding a delay

other problem cad related, i havent used OnShape before so learning the software was cool as i had experince in solidworks the tranisiton wasn't too difficult just learning where to find things 

## what id do differently: 
when placing compoents double check the x and y positons in the pcb software to confim the placement is correct before moving on would save a lot of time 
make sure i use the top layer for pcb routing where i can and then swtich to the second layer if there is crossover

