---
Title: "HydroLarm"
Github: "https://github.com/KingEssa0/HydroLarm"
Description: "An alarm clock for water, to keep you hydrated"
Created_At: "2026-12-31"
Total_Time: "5h"
---


## December 31, 2026: Designed the first case
Today I designed the 3d case. It was a bit harder than I expected, for a few reasons: first of all, finding exact 3d models was proving to be a hard task, as there weren't many available. However, I remembered
GrabCAD, which has a TON of community-made stl/step files, and I found them! However, I then had to position the PCB I made in KiCad and the buzzer such that the USB from the PCB is sticking out for easy plugging in, and the buzzer has to be near the edge so I can cut 6 holes for sound to come out of. Once I was done with that, the last problem was the load cell. I thought that it would be easy: just create like a plate, put the load cell on it, and the plate can go on top of it where the cup will go. However, when I googled load cells, I found out that they are actually quite different, as there are 2 sides; One side is locked down by screws. The other side needs to have flex. What do I mean by that? Well, the whole load cell needs to be able to twist, as that's how it detects weight. So I quickly extruded a rectangle, put the placeholder load cell, and modelled the plate on top. Lastly, I removed the button from KiCad and Fusion as it would be a waste of money and, because I'm planning on making this connected to a companion website thing, I wouldn't need it. Overall, I'm quite impressed that I did this in 2 hours, but I have used Fusion360 and other CAD software for a long time, and I've modeled a lot of time since then. However, I consider this one of my best projects I've created, and I had lots of fun designing it!



Pics:

<img width="802" height="642" alt="image" src="https://github.com/user-attachments/assets/1afaced7-5c10-481b-bf7d-65d90f039ac1" />

<img width="872" height="649" alt="image" src="https://github.com/user-attachments/assets/e3620a03-14fc-40ed-a144-9db13637de97" />

<img width="1214" height="649" alt="image" src="https://github.com/user-attachments/assets/de6677aa-f7c7-4ac3-9426-249d597ea7b2" />

<img width="1470" height="649" alt="image" src="https://github.com/user-attachments/assets/a45c9002-2c27-4ab0-97b8-600508472403" />

<img width="571" height="344" alt="image" src="https://github.com/user-attachments/assets/96463249-e8d6-42ee-a0ef-a73dfff911c6" />

<img width="262" height="179" alt="image" src="https://github.com/user-attachments/assets/40bd1623-8ec0-4bcc-a7a8-7920bcc5cc7a" />

**Total time spent: 2h**






## December 31, 2026: Made the PCB!

I first started by making a simple schematic for the layout. Since I was familiar with KiCad already, it didn't take long for me to add all the things I needed. Then came the hard part.
I moved it to the PCB editor, and I'm not even lying when I say I spent 30+ minutes just tryna find the libraries and footprints for the modules, as they weren't as well known. It's also important
to mention that if I got them wrong, it would cause a lot of problems, and I don't like problems: C. After I loaded them all in, I started sketching the basic look of the PCB. However, there were some 
clear obstacles. First of all, I needed to make sure the PCB would be designed in a way that the USB cable would be able to stick out. Also, I remembered that this was just online. 
Later, I would have to solder them, so I would have to think about that too. Of course, it's not completely done, but for now, it's pretty good, and I'm proud of it.

Schematic:
<img width="1256" height="862" alt="image" src="https://github.com/user-attachments/assets/560d0b86-85de-4119-9bff-6e868faa6be9" />


PCB Top;
<img width="1800" height="1041" alt="image" src="https://github.com/user-attachments/assets/4e2f0b92-7cdc-4c4b-9e5f-848a52086b09" />


PCB Bottom:
<img width="1800" height="1041" alt="image" src="https://github.com/user-attachments/assets/4119e5b8-5726-4b71-8a48-26e758601211" />



**Total time spent: 3h**
