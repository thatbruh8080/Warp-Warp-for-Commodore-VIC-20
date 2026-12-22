# Warp-Warp-for-Commodore-VIC-20
As the name suggests this is a port of Namco's 1981 game Warp & Warp for The Friendly Computer. First project of mine for a 6502 based system (with assembly) using cc65 and ca65 and with background music yooo

Original game's obviously made by Namco in 1981. This's a fan port and I'm not affiliated with these guys (Namco please don't sue me)

<div>
  <img src="./mockup/vice-screen-2026122210543193.png" width="48%"/>
  <img src="./mockup/vice-screen-2026122210550186.png" width="48%"/>
  <img src="./mockup/vice-screen-2026122210552917.png" width="48%"/>
  <img src="./mockup/vice-screen-2026122210555978.png" width="48%"/>
</div>

Basically you play as some dude (Monster Fighter I think) and you have to wipe these things sticking their tongues out, or Berobero as they called, out of the face of two worlds. You can do that in these two worlds, Space World and Maze World. In the middle theres a Warp Zone which occasionally flashes and while that flashes you can go to the Warp Zone and warp to the other world

In Space World you have a gun and you can walk freely shooting down Berobero. Berobero from both worlds would come out of corners so don't camp on corners but you can also keep shooting at them corners. Occasionally some weird animal thing would appear and they give you bonus points if ya shoot em down. Depending on the animal (frog, jellyfish/squid, lobster/crab) you get a different amount of points.

In Maze World (tell me that looks like a maze) you can drop bombs Bomberman-style and have these idiots walk into the bomb's blast radius (make sure you're away from your bombs as well) to wipe em out. Theres no limit to warping between both worlds. 


# Controls

`5` inserts credit from the default MAME days

`1/2` Starts a one-player two-player game

`Cursor keys or IJKL` moves the Monster Fighter (eventually i'll add the ability for more control options and the ability to redefine keys but unfortunately keyboard is the only option)

`A` shoots/leaves a bomb

# Keep in mind that

This game is a cartridge game and runs unexpanded so you don't need stuff like RAM expanders or disk drives (why?)

This one also expands the resolution "a little" (26x25, or 208x200 pixels) to cram Maze World and get back to the original 20 Berobero. Thats thanks to the fact that the VIC-I was real flexible with display. (But mostly to cram Maze World in so the pathways are always 16 pixels wide, on a regular 22x23 resolution (176x184) Maze World would be unplayable due to differing pathways) I don't really have an original VIC-20 and an NTSC and PAL television so I only had an emulator, VICE, to test it.


PAL obviously does it perfectly because PAL had a higher vertical resolution so ya could see EVERYTHING. Clear winner here. 

In NTSC the game surprisingly didn't crop out anything important, like all it did was just crop out the edges in the playfield walls and even then you could still read anything. But even then you need to keep overscan in mind if you're going to play it on an NTSC VIC-20 on an NTSC television/monitor cause I only saw that with VICE. I'll recommend a monitor where you can adjust the display like a Commodore 1084
