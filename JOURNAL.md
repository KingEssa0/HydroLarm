---
Title: "HydroLarm"
Github: "https://github.com/KingEssa0/HydroLarm"
Description: "An alarm clock for water, to keep you hydrated"
Created_At: "2026-12-31"
Total_Time: "5h"
total_time: "8h"
---

# December 31, 2026: Designed the first case
<!-- fabricate:entry 8745 -->

Today I designed the 3d case. It was a bit harder than I expected, for a few reasons: first of all, finding exact 3d models was proving to be a hard task, as there weren't many available. However, I remembered
GrabCAD, which has a TON of community-made stl/step files, and I found them! However, I then had to position the PCB I made in KiCad and the buzzer such that the USB from the PCB is sticking out for easy plugging in, and the buzzer has to be near the edge so I can cut 6 holes for sound to come out of. Once I was done with that, the last problem was the load cell. I thought that it would be easy: just create like a plate, put the load cell on it, and the plate can go on top of it where the cup will go. However, when I googled load cells, I found out that they are actually quite different, as there are 2 sides; One side is locked down by screws. The other side needs to have flex. What do I mean by that? Well, the whole load cell needs to be able to twist, as that's how it detects weight. So I quickly extruded a rectangle, put the placeholder load cell, and modelled the plate on top. Lastly, I removed the button from KiCad and Fusion as it would be a waste of money and, because I'm planning on making this connected to a companion website thing, I wouldn't need it. Overall, I'm quite impressed that I did this in 2 hours, but I have used Fusion360 and other CAD software for a long time, and I've modeled a lot of time since then. However, I consider this one of my best projects I've created, and I had lots of fun designing it!



Pics:

<img width="802" height="642" alt="image" src="https://fabricate.hackclub-assets.com/4634fec5bb4aa46ae7d5ac6ea0edc1339c4d1cb3e8fc4b09791d037e6e0ca607/image-png/1afaced7-5c10-481b-bf7d-65d90f039ac1.png" />

<img width="872" height="649" alt="image" src="https://fabricate.hackclub-assets.com/d739ce09ae0cf80e197f1d8d69b7a776048c4d191733755ae7b371419be51516/image-png/e3620a03-14fc-40ed-a144-9db13637de97.png" />

<img width="1214" height="649" alt="image" src="https://fabricate.hackclub-assets.com/db60db63cd331490aad0d4c8ccac3d655f8575a98b7c636840db429a50616a89/image-png/de6677aa-f7c7-4ac3-9426-249d597ea7b2.png" />

<img width="1470" height="649" alt="image" src="https://fabricate.hackclub-assets.com/53f59233324dcfca65f885694d269867bc3e1bcc78f2a9088327f49e7d91f055/image-png/a45c9002-2c27-4ab0-97b8-600508472403.png" />

<img width="571" height="344" alt="image" src="https://fabricate.hackclub-assets.com/d8c53d242af877541ee7e7f79769081cd75703426d1af80cf8bf429fc409cdde/image-png/96463249-e8d6-42ee-a0ef-a73dfff911c6.png" />

<img width="262" height="179" alt="image" src="https://fabricate.hackclub-assets.com/a4b6086e6fe5aa4658f8a184904f042f651a218a6e6d3b5af850fd654fad3585/image-png/40bd1623-8ec0-4bcc-a7a8-7920bcc5cc7a.png" />

**Total time spent: 2h**

# December 31, 2026 (entry 2): Made the PCB!
<!-- fabricate:entry 8640 -->

I first started by making a simple schematic for the layout. Since I was familiar with KiCad already, it didn't take long for me to add all the things I needed. Then came the hard part.
I moved it to the PCB editor, and I'm not even lying when I say I spent 30+ minutes just tryna find the libraries and footprints for the modules, as they weren't as well known. It's also important
to mention that if I got them wrong, it would cause a lot of problems, and I don't like problems: C. After I loaded them all in, I started sketching the basic look of the PCB. However, there were some 
clear obstacles. First of all, I needed to make sure the PCB would be designed in a way that the USB cable would be able to stick out. Also, I remembered that this was just online. 
Later, I would have to solder them, so I would have to think about that too. Of course, it's not completely done, but for now, it's pretty good, and I'm proud of it.

Schematic:
<img width="1256" height="862" alt="image" src="https://fabricate.hackclub-assets.com/fd663bdb21b18f7f1bec94925e1e48773fe036e7f84f327a748c59c04c1a1f0c/image-png/560d0b86-85de-4119-9bff-6e868faa6be9.png" />


PCB Top;
<img width="1800" height="1041" alt="image" src="https://fabricate.hackclub-assets.com/48c284bcb579d772c4689bf48ce22c70100d6530f67694a3243adf59ab8785d5/image-png/4e2f0b92-7cdc-4c4b-9e5f-848a52086b09.png" />


PCB Bottom:
<img width="1800" height="1041" alt="image" src="https://fabricate.hackclub-assets.com/fc82ee228822cd816db0935e4ff58595034ea5a1a799aad6d19bb7ce56d3b39c/image-png/4119e5b8-5726-4b71-8a48-26e758601211.png" />

**Total time spent: 3h**

# January 1, 2027: Coded the firmware
<!-- fabricate:entry 8754 -->

*sigh*

This was so so so so so so so so so so challenging (was that enough so's?). I'm not gonna go into the nitty-gritty, but essentially, I wanted the firmware to be a simple, terminal-like thing. Basically:

There will be a calib test:
-- Place the cup with no water -- record weight

After that, the person will set what interval to time.

Lastly, when the interval hits, the buzzer beeps if the weight is that of a cup with water; if the weight is empty, don't beep
Then, detect when the weight hits 0 and stop beeping
If the new weight is that of a cup with water, keep beeping. If the new weight is that of an empty cup, stop
Then, after 1 minute, beep again to let the person fill the cup
wait till weight goes from: weight of empty cup --> weight of 0 --> weight of water cup
Keep beeping till weight goes to the weight of a water cup, and repeat


yea, its a handful, but its actually not that hard to code it. The real challenge was, detecting a "cup" vs "nothing", as those were 2 very similar things. However, I solved that with a simple alg (thanks google): relative weight = (reading − bare platform) / (empty cup − bare platform). This allows a 10% tolerance, so its easy to detect. My next problem was, I didnt have the hardware, so I had to wing it! But then I found online stuff that "act" like an esp32, load cell, etc., so i got some testing, i guess? Timing was easy, just used millis() thing on an ESP32. Overall, its text based, but I think its fine. Im super proud of this

![](https://fabricate.hackclub-assets.com/7d8608c5e8b321e6c197acc7b4f4cfb1155e0af24ddce134488125715cf11652/image-png/image.png)

**Total time spent: 3h**
