; Two fixed 8 KiB blocks, no RAM expansion or bank switching.
.segment "CRT"
.byte "vic20 cartridge ",0,0,0,64,1,0
.res 10,0
.byte "worp"
.res 28,0
.byte "chip",0,0,$20,$10,0,0,0,0,$60,0,$20,0
.segment "CHIP5"
.byte "chip",0,0,$20,$10,0,0,0,0,$a0,0,$20,0
.segment "ZEROPAGE"
notes: .res 2
fxp: .res 2
ptr: .res 2
cx: .res 1
cy: .res 1
tmp: .res 1
val: .res 1
index: .res 1
hue: .res 1
.segment "BSS"
mode: .res 1
credits: .res 1
high: .res 3
prevkeys: .res 1
held: .res 1
pressed: .res 1
matrix: .res 8
direction: .res 1
seed: .res 1
score: .res 3
threshold: .res 3
lives: .res 1
round: .res 1
maze: .res 1
remaining: .res 1
reserve: .res 1
corners: .res 4
wave: .res 1
power: .res 1
streak: .res 1
chain: .res 1
timer: .res 1
tick: .res 1
portal: .res 1
warpclock: .res 1
grace: .res 1
spawnclock: .res 1
reload: .res 1
fuse: .res 1
bx: .res 1
by: .res 1
radius: .res 1
caught: .res 1
bonus: .res 1
btime: .res 1
xx: .res 10
yy: .res 10
dd: .res 10
speed: .res 10
kind: .res 5
hit: .res 5
target: .res 1
trydir: .res 1
attempt: .res 1
distx: .res 1
disty: .res 1
count: .res 1
firstkind: .res 1
lim: .res 4
snd: .res 1
spos: .res 1
music: .res 1
beat: .res 1
holda: .res 1
oldx: .res 1
oldy: .res 1
oldd: .res 1
blink: .res 1
age: .res 5
lastvar:
dirs: .res 1
record: .res 1
demo: .res 1
variant: .res 1
assist: .res 1
.segment "PLAY"
.export _play_tick
.macpack longbranch
SCREEN=$1c00
COLOR=$9400
.macro msg label,col,row
 lda #<label
 sta ptr
 lda #>label
 sta ptr+1
 ldy #row
 lda #col
 jsr print
.endmacro
initgame:
 lda #0
 ldx #lastvar-mode-1
: sta mode,x
 dex
 bpl :-
 sta assist
 sta dirs
 sta demo
 sta variant
 sta record
 sta $9122
 lda #255
 sta $9123
 lda #93
 sta seed
 ldx #0
: lda morechars,x
 sta $16b0,x
 inx
 cpx #(moreend-morechars)
 bne :-
 rts
keys:
 ldx #7
@scan:
 lda select,x
 sta $9121
 nop
 nop
 lda $9120
 eor #255
 sta matrix,x
 dex
 bpl @scan
 lda #255
 sta $9121
 lda matrix+1
 and #4
 sta held
 lda matrix+2
 and #1
 asl
 ora held
 sta held
 lda matrix
 and #1
 ora held
 sta held
 eor prevkeys
 and held
 sta pressed
 lda held
 sta prevkeys
 lda matrix+4
 and #6
 sta val
 lda matrix+4
 and #32
 beq :+
 inc val
: lda matrix+5
 and #4
 asl
 ora val
 sta val
 lda matrix+1
 and #8
 bne :+
 lda matrix+6
 and #16
: cmp #1
 ldx #0
 bcc :+
 inx
: lda matrix+7
 and #8
 beq :+
 lda bits,x
 ora val
 sta val
: lda matrix+7
 and #4
 beq :+
 lda bits+4,x
 ora val
 sta val
: lda dirs
 eor val
 and val
 ldx val
 stx dirs
 beq @none
 cmp #0
 beq @keep
 ldx #0
 stx speed
 ldx #4
 stx assist
 bne @pick
@keep:
 ldx direction
 cpx #4
 bcs :+
 lda bits,x
 and val
 bne @set
: lda val
@pick:
 ldx #0
: lsr
 bcs @set
 inx
 bne :-
@none:
 ldx #255
@set:
 stx direction
 rts
bits: .byte 1,2,4,8,8,4
select: .byte 254,253,251,247,239,223,191,127
random:
 lda seed
 asl
 bcc :+
 eor #$1d
: sta seed
 rts
locate:
 clc
 adc rowlo,y
 sta scr
 sta ink
 lda rowhi,y
 adc #0
 sta scr+1
 eor #$88
 sta ink+1
 rts
print:
 jsr locate
 ldy #0
: lda (ptr),y
 cmp #255
 beq done
 sta (scr),y
 lda #1
 sta (ink),y
 iny
 bne :-
done: rts
wipe:
 lda #0
 sta saved
 sta last+1
 sta shot+4
 ldx #0
: sta SCREEN,x
 sta SCREEN+256,x
 sta SCREEN+394,x
 inx
 bne :-
 lda #1
: sta COLOR,x
 sta COLOR+256,x
 sta COLOR+394,x
 inx
 bne :-
 rts
silence:
 lda #0
 sta $900a
 sta $900b
 sta $900c
 sta $900d
 sta $900e
 sta snd
 sta beat
 sta music
 rts
_play_tick:
 jsr keys
 jsr random
 lda pressed
 and #2
 beq @dispatch
 lda credits
 cmp #9
 bcs @dispatch
 inc credits
 lda demo
 beq :+
 lda #0
 sta demo
 sta mode
: lda mode
 cmp #2
 bcs @dispatch
 jsr coinscreen
@dispatch:
 lda demo
 beq @normal
 lda mode
 cmp #3
 jne @back
 inc tick
 lda tick
 and #31
 bne :+
 dec demo
 jeq @back
 lda seed
 and #3
 sta blink
: lda blink
 sta direction
 lda #4
 sta held
 sta pressed
 jsr playing
 jmp @handled
@normal:
 lda mode
 jeq @return
 cmp #1
 bne @timed
 jsr audioframe
 inc blink
 lda blink
 and #31
 bne :+
 jsr blinkprompt
: lda pressed
 and #1
 jeq @handled
 dec credits
 jsr newgame
 jmp @handled
@timed:
 jsr audioframe
 inc tick
 lda mode
 cmp #3
 bne @wait
 jsr playing
 jmp @handled
@wait:
 cmp #6
 bne :+
 jsr flash
: dec timer
 beq @expire
 lda mode
 cmp #7
 bne :+
 jsr warpflash
 jmp @handled
: cmp #4
 jne @handled
 lda timer
 and #15
 jne @handled
 jsr dying
 jmp @handled
@expire:
 lda mode
 cmp #2
 jeq @begin
 cmp #4
 beq @lost
 cmp #5
 beq @next
 cmp #7
 jeq @begin
 cmp #6
 bne @exit
 ldx #9
 lda #0
: sta SCREEN+7*26+8,x
 dex
 bpl :-
 lda #8
 sta mode
 lda #108
 sta timer
 jmp @handled
@exit:
 lda credits
 beq @back
 jsr coinscreen
 jmp @handled
@back:
 lda #0
 sta demo
 jsr wipe
 jsr silence
 lda #0
 sta mode
 lda #2
 bne @return
@next:
 jsr newround
 jmp @handled
@lost:
 dec lives
 beq @gameover
 jsr readyplayer
 jmp @handled
@gameover:
 jsr silence
 msg onetxt,8,7
 msg overtxt,9,15
 lda #6
 sta mode
 lda #120
 sta timer
 lda record
 beq @handled
 lda #245
 sta timer
 lda #<fanfare
 sta notes
 lda #>fanfare
 sta notes+1
 lda #1
 sta beat
 jmp @handled
@begin:
 jsr startfield
@handled:
 lda #1
@return:
 ldx #0
 rts
flash:
 lda record
 jeq @done
 lda timer
 and #7
 jne @done
 lda timer
 and #16
 beq @normal
 lda #1
 bne @paint
@normal:
 lda maze
 beq :+
 lda #5
 bne @paint
: lda #3
@paint:
 ldx #51
: sta COLOR+26,x
 sta COLOR+546,x
 dex
 bpl :-
 sta hue
 ldx #20
@side:
 txa
 tay
 lda #0
 jsr locate
 lda hue
 ldy #0
 sta (ink),y
 ldy #25
 sta (ink),y
 dex
 cpx #2
 bne @side
@done:
 rts
warpflash:
 jsr undosprites
 lda timer
 cmp #64
 bne :+
 lda maze
 eor #1
 sta maze
 jsr silence
 jsr resetactors
 jsr board
 lda #64
 sta timer
: lda timer
 cmp #65
 bcc @draw
 sec
 sbc #65
 sta tick
 jsr gates
@draw:
 jmp render
blinkprompt:
 ldx #16
@next:
 lda blink
 and #32
 bne @out
 lda inserttxt,x
 jmp @write
@out:
 lda #0
@write:
 sta SCREEN+7*26+4,x
 dex
 bpl @next
 rts
coinscreen:
 lda #0
 sta blink
 jsr silence
 lda #9
 jsr effect
 jsr wipe
 lda #1
 sta mode
 jsr hud
 msg inserttxt,4,7
 msg solotxt,6,9
 msg extratxt,3,14
 msg extra2txt,3,16
 msg credittxt,1,24
 ldx credits
 lda digits,x
 sta SCREEN+24*26+9
 ldx #21
: lda brand+22,x
 sta SCREEN+20*26+2,x
 lda brand,x
 sta SCREEN+19*26+2,x
 dex
 bpl :-
 ldx #11
: lda logo,x
 sta SCREEN+22*26+7,x
 lda #2
 sta COLOR+22*26+7,x
 dex
 bpl :-
 rts
newgame:
 lda #0
 ldx #lastvar-score-1
: sta score,x
 dex
 bpl :-
 lda #$80
 sta threshold+1
 lda #3
 sta lives
 lda #0
 sta record
 jsr newround
 dec music
 rts
newround:
 inc round
 lda #20
 sta remaining
 lda #0
 sta maze
 sta power
 lda #1
 sta wave
 ldx #3
 lda #5
: sta corners,x
 dex
 bpl :-
 lda #20
 sta reserve
readyplayer:
 jsr silence
 jsr resetactors
 inc music
 jsr board
 msg onetxt,8,7
 msg gotxt,11,15
 lda #2
 sta mode
 lda #226
 sta timer
 rts
resetactors:
 lda #0
 ldx #lastvar-timer-1
: sta timer,x
 dex
 bpl :-
 sta streak
 sta shot+4
 lda #24
 sta xx
 lda #22
 sta yy
 lda #3
 sta dd
 lda #120
 sta grace
 sta spawnclock
 lda #150
 ldy maze
 beq :+
 lda #126
: sta warpclock
 rts
startfield:
 jsr silence
 jsr board
 lda #3
 sta mode
 lda #0
 sta tick
 jmp render
hud:
 msg toptxt,1,0
drawscore:
 ldx #2
 ldy #0
@digits:
 lda score,x
 jsr pair
 lda tmp
 sta SCREEN+5,y
 lda val
 sta SCREEN+6,y
 lda high,x
 jsr pair
 lda tmp
 sta SCREEN+19,y
 lda val
 sta SCREEN+20,y
 iny
 iny
 dex
 bpl @digits
 rts
pair:
 stx index
 pha
 lsr
 lsr
 lsr
 lsr
 tax
 lda digits,x
 sta tmp
 pla
 and #15
 tax
 lda digits,x
 sta val
 ldx index
 rts
; low two decimal bytes in A,Y
award:
 ldx demo
 beq :+
 rts
: sed
 clc
 adc score
 sta score
 tya
 adc score+1
 sta score+1
 lda score+2
 adc #0
 sta score+2
 cld
 ldx #2
: lda score,x
 cmp high,x
 bcc @check
 bne @record
 dex
 bpl :-
 bmi @check
@record:
 lda #1
 sta record
@copy:
 lda score,x
 sta high,x
 dex
 bpl @copy
@check:
 lda score+2
 cmp threshold+2
 bcc @done
 bne @life
 lda score+1
 cmp threshold+1
 bcc @done
@life:
 sed
 clc
 lda threshold+2
 adc #3
 sta threshold+2
 cld
 inc lives
 jsr status
@done:
 jmp drawscore
board:
 jsr wipe
 jsr hud
 lda maze
 beq :+
 lda #5
 bne @color
: lda #3
@color:
 sta hue
 ldx #51
: lda #64
 sta SCREEN+26,x
 sta SCREEN+546,x
 lda hue
 sta COLOR+26,x
 sta COLOR+546,x
 dex
 bpl :-
 ldx #0
@ends:
 lda edge,x
 sta SCREEN+26
 lda edge+1,x
 sta SCREEN+51
 lda edge+4,x
 sta SCREEN+572
 lda edge+5,x
 sta SCREEN+597
 ldy #3
@side:
 sty tmp
 lda #0
 jsr locate
 ldy #0
 lda #64
 sta (scr),y
 ldy #25
 sta (scr),y
 lda hue
 sta (ink),y
 ldy #0
 sta (ink),y
 ldy tmp
 iny
 cpy #21
 bne @side
 jsr counters
 lda maze
 beq @gate
 ldx #15
@blocks:
 lda wx,x
 ldy wy,x
 jsr locate
 ldy #0
 lda #4
 sta hue
 jsr square
 dex
 bpl @blocks
 lda #4
 sta hue
 ldy #5
 jsr slab
 ldy #17
 jsr slab
@gate:
 jsr gates
status:
 ldx #0
 lda #0
: sta SCREEN+598,x
 inx
 cpx #52
 bne :-
 ldx lives
 dex
 beq @flags
 cpx #5
 bcc :+
 ldx #5
: ldy #1
@life:
 lda lifeicon
 sta SCREEN+598,y
 lda lifeicon+1
 sta SCREEN+599,y
 lda lifeicon+2
 sta SCREEN+624,y
 lda lifeicon+3
 sta SCREEN+625,y
 iny
 iny
 dex
 bne @life
@flags:
 ldx round
 cpx #11
 bcc :+
 ldx #10
: ldy #24
@flag:
 lda flagicon
 sta SCREEN+598,y
 lda flagicon+1
 sta SCREEN+624,y
 lda #7
 sta COLOR+598,y
 sta COLOR+624,y
 dey
 dex
 bne @flag
 rts
wx: .byte 3,7,17,21,3,7,17,21,3,7,17,21,3,7,17,21
wy: .byte 5,5,5,5,9,9,9,9,13,13,13,13,17,17,17,17
square:
 lda #60
 sta (scr),y
 iny
 lda #61
 sta (scr),y
 ldy #26
 lda #62
 sta (scr),y
 iny
 lda #63
 sta (scr),y
 jmp color4
counters:
 ldx #3
@corner:
 lda #0
 sta count
@loop:
 lda count
 asl
 clc
 adc #1
 sta tmp
 txa
 and #1
 beq :+
 lda #24
 sec
 sbc tmp
 sta tmp
: ldy #1
 cpx #2
 bcc :+
 ldy #21
: lda tmp
 jsr locate
 ldy #3
@icon:
 lda count
 cmp corners,x
 bcs @blank
 lda bugs,y
 jmp @put
@blank:
 lda #64
@put:
 sty val
 pha
 lda quad,y
 tay
 pla
 sta (scr),y
 ldy val
 dey
 bpl @icon
 inc count
 lda count
 cmp #5
 bcc @loop
 dex
 bpl @corner
 rts
quad: .byte 0,1,26,27
gates:
 lda maze
 beq :+
 lda #7
 bne @set
: lda #5
@set:
 sta hue
 lda portal
 beq @normal
 lda tick
 and #16
 bne @normal
 lda #1
 sta hue
@normal:
 ldy #9
 jsr slab
 ldy #13
slab:
 lda #11
 jsr locate
 ldx #7
@loop:
 ldy rows8,x
 lda hue
 sta (ink),y
 cmp #1
 bne :+
 lda opengate,x
 jmp @put
: lda solidgate,x
@put:
 sta (scr),y
 dex
 bpl @loop
 rts
rows8: .byte 0,1,2,3,26,27,28,29
color4:
 ldy #3
: sty val
 lda quad,y
 tay
 lda hue
 sta (ink),y
 ldy val
 dey
 bpl :-
 rts
; Coordinates are in half cells. Collide against unpainted scenery.
pos:
 lda yy,x
 lsr
 tay
 lda xx,x
 lsr
 jmp locate
move:
 ldy trydir
 lda xx,x
 clc
 adc vx,y
 sta cx
 lda yy,x
 clc
 adc vy,y
 sta cy
 lda cx
 cmp #2
 bcc blocked
 cmp #47
 bcs blocked
 lda cy
 cmp #6
 bcc blocked
 cmp #39
 bcs blocked
 lsr
 tay
 lda cx
 lsr
 jsr locate
 ldy #0
 lda (scr),y
 bne blocked
 lda cx
 and #1
 clc
 adc #1
 tay
 lda (scr),y
 bne blocked
 lda cy
 and #1
 beq :+
 tya
 adc #26
 tay
: tya
 clc
 adc #26
 tay
 lda (scr),y
 bne blocked
 lda cy
 and #1
 beq :+
 ldy #52
 bne @left
: ldy #26
@left:
 lda (scr),y
 bne blocked
 lda cx
 sta xx,x
 lda cy
 sta yy,x
 lda trydir
 sta dd,x
 sec
 rts
blocked:
 clc
 rts
vx: .byte 0,0,255,1
vy: .byte 1,255,0,0
; Return absolute separation between actor X and cx/cy
distance:
 lda xx,x
 sec
 sbc cx
 bcs :+
 eor #255
 adc #1
: sta distx
 lda yy,x
 sec
 sbc cy
 bcs :+
 eor #255
 adc #1
: sta disty
 rts
near:
 jsr distance
 lda distx
 cmp #3
 bcs :+
 lda disty
 cmp #3
: rts
playerxy:
 lda xx
 sta cx
 lda yy
 sta cy
 rts
playing:
 lda tick
 and #1
 beq @frame
 lda pressed
 and #4
 beq :+
 sta holda
: rts
@frame:
 jsr undosprites
 jsr _erase_shot
 lda tick
 and #15
 bne :+
 jsr gates
: lda grace
 beq :+
 dec grace
 dec grace
: lda portal
 beq @clock
 dec portal
 bne @controls
 jsr gates
 lda #150
 ldy maze
 beq :+
 lda #126
: sta warpclock
 bne @controls
@clock:
 lda tick
 and #7
 bne @controls
 dec warpclock
 bne @controls
 lda #240
 sta portal
 jsr gates
@controls:
 lda speed
 beq @walk
 dec speed
 jne @fire
@walk:
 lda direction
 jmi @fire
 sta trydir
 ldx #0
 lda dd
 eor direction
 and #2
 jeq @straight
 lda xx
 ora yy
 and #1
 bne @align
 jsr move
 jcs @turned
 lda assist
 bne @slide
 ldy dd
 lda bits,y
 and dirs
 jeq @fire
@slide:
 lda dd
 sta trydir
 jsr move
 jcc @fire
 lda assist
 jeq @ok
 dec assist
 jmp @ok
@align:
 lda maze
 beq @slide
 ; If the turn is just behind us, back up four pixels.
 lda xx
 sta oldx
 lda yy
 sta oldy
 lda dd
 sta oldd
 eor #1
 sta trydir
 jsr move
 bcc @slide
 lda direction
 sta trydir
 jsr move
 php
 lda oldx
 sta xx
 lda oldy
 sta yy
 lda oldd
 sta dd
 plp
 bcc @slide
 lda oldd
 eor #1
 sta trydir
 jsr move
 lda oldd
 sta dd
 jmp @ok
@straight:
 jsr move
 jcc @fire
@turned:
 lda #0
 sta assist
@ok:
 lda #3
 sta speed
@fire:
 jsr weapons
 jsr enemies
 lda mode
 cmp #3
 jne @draw
 jsr bonusmove
 jsr collisions
 lda mode
 cmp #3
 jne @draw
 lda remaining
 bne @warp
 lda #5
 sta mode
 lda #150
 sta timer
 msg clearmsgtxt,8,11
 jsr silence
 lda #7
 jmp effect
@warp:
 lda portal
 beq @draw
 lda yy
 cmp #22
 bne @draw
 lda xx
 cmp #22
 bcc @draw
 cmp #27
 bcs @draw
 lda #7
 sta mode
 lda #130
 sta timer
 lda #0
 sta shot+4
 sta fuse
 jsr silence
 lda #5
 jsr effect
 jmp warpflash
@draw:
 jmp render
step:
 ; Finish the current half-cell before turning a corner.
 lda xx,x
 and #1
 beq :+
 lda trydir
 cmp #2
 bcs @go
 jmp @old
: lda yy,x
 and #1
 beq @go
 lda trydir
 cmp #2
 bcc @go
@old:
 lda dd,x
 sta trydir
@go:
 jmp move
weapons:
 lda reload
 beq :+
 dec reload
: lda maze
 bne bombs
 lda held
 ora holda
 and #4
 beq @travel
 lda #0
 sta holda
 lda shot+4
 ora reload
 bne @travel
 ldy dd
 lda xx
 asl
 asl
 clc
 adc muzzleX,y
 sta shot
 lda yy
 asl
 asl
 clc
 adc muzzleY,y
 sta shot+1
 lda gunX,y
 sta shot+2
 lda gunY,y
 sta shot+3
 lda #52
 sta shot+4
 lda #6
 sta reload
 lda #1
 jsr effect
@travel:
 rts
muzzleX: .byte 6,6,252,16
muzzleY: .byte 16,252,6,6
gunX: .byte 0,0,252,4
gunY: .byte 4,252,0,0
bombs:
 lda fuse
 beq @drop
 cmp #15
 bcc @burn
 lda held
 and #4
 beq @released
 lda holda
 beq @released
 lda fuse
 cmp #110
 bcs @released
 inc fuse
 rts
@released:
 lda #0
 sta holda
 lda fuse
 cmp #15
 beq @burn
 and #7
 bne @burn
 lda #2
 jsr effect
@burn:
 dec fuse
 lda fuse
 cmp #14
 bne @done
 lda #3
 jsr effect
@done:
 rts
@drop:
 lda pressed
 ora holda
 and #4
 beq @done
 lda #4
 sta holda
 lda xx
 and #254
 sta bx
 lda yy
 and #254
 sta by
 lda #60
 sta fuse
 lda #0
 sta caught
 lda #2
 jmp effect
enemies:
 lda spawnclock
 beq @find
 dec spawnclock
 dec spawnclock
 jmp @start
@find:
 ldx #1
: lda xx,x
 ora hit,x
 beq @free
 inx
 cpx #5
 bne :-
 jmp @start
@free:
 lda remaining
 jeq @start
 sec
 sbc reserve
 sta val
 ldy #4
: lda xx,y
 beq :+
 lda hit,y
 bne :+
 dec val
: dey
 bne :--
 lda val
 bne @reenter
 lda reserve
 jeq @start
 ldy wave
@choose:
 lda corners,y
 bne @found
 lda spawnnext,y
 tay
 jmp @choose
@found:
 jsr occupied
 bcc @start
 dec reserve
 lda corners,y
 sec
 sbc #1
 sta corners,y
 lda spawnnext,y
 sta wave
 txa
 pha
 tya
 pha
 jsr counters
 pla
 tay
 pla
 tax
 jmp @spawn
@reenter:
 jsr random
 and #3
 tay
 jsr occupied
 bcc @start
@spawn:
 lda spx,y
 sta xx,x
 lda spy,y
 sta yy,x
 lda spd,y
 sta dd,x
 lda #86
 sta age,x
 lda #0
 sta kind,x
 sta speed,x
 lda #60
 sta spawnclock
@start:
 ldx #4
@next:
 stx target
 lda hit,x
 beq :+
 ; hit countdown is consumed by render
 jmp @skip
: lda xx,x
 jeq @skip
 lda tick
 and #7
 bne @pace
 lda kind,x
 cmp #2
 bcs @pace
 dec age,x
 bne @pace
 inc kind,x
 lda #86
 sta age,x
@pace:
 lda speed,x
 beq @pick
 dec speed,x
 jne @skip
@pick:
 lda xx,x
 sta oldx
 lda yy,x
 sta oldy
 lda dd,x
 sta oldd
 lda #4
 sta attempt
 lda oldd
 sta trydir
 lda oldx
 ora oldy
 and #1
 bne @try
 jsr steer
@try:
 jsr step
 bcc @failed
 lda xx,x
 sta cx
 lda yy,x
 sta cy
 ldx #4
@other:
 cpx target
 beq @nextcheck
 lda xx,x
 beq @nextcheck
 jsr near
 bcc @crowded
@nextcheck:
 dex
 bne @other
 ldx target
 jmp @moved
@crowded:
 ldx target
 lda oldx
 sta xx,x
 lda oldy
 sta yy,x
 lda oldd
 sta dd,x
@failed:
 dec attempt
 beq @moved
 lda oldx
 ora oldy
 and #1
 beq @turn
 lda oldd
 eor #1
 sta trydir
 jmp @try
@turn:
 lda trydir
 ldy attempt
 cpy #2
 beq :+
 eor #2
 jmp @retry
: eor #1
@retry:
 sta trydir
 jmp @try
@moved:
 lda #4
 ldy remaining
 cpy #3
 bcc @fast
 ldy round
 cpy #3
 bcc :+
 lda #3
 bne :+
@fast:
 lda #2
: sta speed,x
 lda maze
 bne @skip
 jsr launch
@skip:
 ldx target
 dex
 jne @next
 lda maze
 bne @done
 ldx #8
@missile:
 lda xx,x
 beq @advance
 dec speed,x
 bne @advance
 lda #3
 sta speed,x
 ldy dd,x
 lda xx,x
 clc
 adc vx,y
 sta xx,x
 cmp #2
 bcc @remove
 cmp #50
 bcs @remove
 lda yy,x
 clc
 adc vy,y
 sta yy,x
 cmp #6
 bcc @remove
 cmp #42
 bcs @remove
 jsr pos
 ldy #0
 lda (scr),y
 beq @advance
@remove:
 lda #0
 sta xx,x
@advance:
 dex
 cpx #4
 bne @missile
@done:
 rts
occupied:
 stx target
 lda spx,y
 sta cx
 lda spy,y
 sta cy
 ldx #4
: lda xx,x
 beq @next
 jsr near
 bcc @exit
@next:
 dex
 bne :-
 sec
@exit:
 ldx target
 rts
spawnnext: .byte 2,3,1,0
spx: .byte 2,46,2,46
spy: .byte 6,6,38,38
spd: .byte 0,2,3,1
aim:
 jsr playerxy
 jsr distance
 lda distx
 cmp disty
 bcc @vertical
 lda xx,x
 cmp xx
 lda #3
 bcc @store
 lda #2
 bne @store
@vertical:
 lda yy,x
 cmp yy
 lda #0
 bcc @store
 lda #1
@store:
 sta trydir
 rts
originx: .byte 2,2,0,3
originy: .byte 3,0,2,2
launch:
 lda xx+4,x
 bne @end
 jsr random
 and #15
 bne @end
 jsr aim
 ldy trydir
 tya
 sta dd+4,x
 lda xx,x
 clc
 adc originx,y
 sta xx+4,x
 lda yy,x
 clc
 adc originy,y
 sta yy+4,x
 lda #1
 sta speed+4,x
@end:
 rts
bonusmove:
 lda bonus
 bne @walk
 lda btime
 beq @done
 ; Select the opposite edge from the two diagonals.
 lda yy
 clc
 adc #2
 cmp xx
 bcc @right
 lda xx
 adc yy
 cmp #47
 ldy #1
 bcs @test
 ldy #3
 bne @test
@right:
 lda xx
 adc yy
 cmp #46
 ldy #0
 bcs @test
 ldy #2
@test:
 jsr occupied
 bcc @done
 lda spx,y
 sta xx+9
 lda spy,y
 sta yy+9
 lda spd,y
 sta dd+9
 lda btime
 sta bonus
 lda #0
 sta btime
 sta speed+9
@done:
 rts
@walk:
 inc speed+9
 lda speed+9
 and #7
 bne @done
 ldx #9
 lda dd,x
 sta trydir
 jsr move
 bcc @leave
 jsr move
 bcs @done
@leave:
 lda #0
 sta bonus
 sta xx+9
 rts
collisions:
 lda fuse
 beq @rocket
 cmp #15
 bcs @rocket
 jsr blastsize
 ldx #0
 jsr burning
 jcs die
@rocket:
 lda shot+4
 beq @enemy
 lda shot
 lsr
 lsr
 sta cx
 lda shot+1
 lsr
 lsr
 sta cy
 lda bonus
 beq @enemy
 ldx #9
 jsr inside
 bcs @enemy
 lda #0
 sta shot+4
 sta xx+9
 ldx bonus
 ldy prizes-1,x
 sta bonus
 jsr award
 lda #4
 jsr effect
@enemy:
 lda grace
 bne :+
 lda bonus
 beq :+
 jsr playerxy
 ldx #9
 jsr near
 jcc die
: ldx #4
@check:
 stx target
 lda xx,x
 beq @next
 lda hit,x
 bne @next
 lda maze
 beq @shoot
 lda fuse
 beq @contact
 cmp #15
 bcs @contact
 jsr burning
 bcs @kill
 bcc @contact
@shoot:
 lda shot+4
 beq @contact
 lda shot
 lsr
 lsr
 sta cx
 lda shot+1
 lsr
 lsr
 sta cy
 jsr inside
 bcs @contact
 lda #0
 sta shot+4
@kill:
 jsr kill
 jmp @next
@contact:
 lda grace
 bne @next
 jsr playerxy
 jsr near
 bcc die
@next:
 ldx target
 dex
 bne @check
 lda grace
 ora maze
 bne @return
 ldx #8
@bullet:
 lda xx,x
 beq @more
 sta cx
 lda yy,x
 sta cy
 stx target
 ldx #0
 jsr inside
 bcc die
 ldx target
@more:
 dex
 cpx #4
 bne @bullet
@return:
 rts
inside:
 lda cx
 sec
 sbc xx,x
 cmp #4
 bcs :+
 lda cy
 sec
 sbc yy,x
 cmp #4
: rts
die:
 lda #4
 sta mode
 lda #64
 sta timer
 lda #0
 sta power
 sta shot+4
 jsr silence
 lda #6
 jmp effect
dying:
 jsr undosprites
 jmp render
prizes: .byte $05,$10,$20
points: .byte $60,$90,$50
hundreds: .byte 0,0,1
adjust: .byte $40,$10,$50
adjhi: .byte 4,4,3
kill:
 lda #4
 sta hit,x
 dec remaining
 lda maze
 beq @gun
 inc caught
 lda power
 cmp #4
 bcs :+
 inc power
: ldy caught
 cpy #2
 beq @second
 bcs @multi
 lda kind,x
 sta firstkind
 jmp @base
@second:
 ldy firstkind
 lda adjust,y
 pha
 lda adjhi,y
 tay
 pla
 jmp @score
@multi:
 lda #0
 ldy #5
 ldx caught
 cpx #4
 bcc :+
 ldy #$10
: jmp @score
@gun:
 lda kind,x
 cmp chain
 beq :+
 sta chain
 lda #0
 sta streak
: inc streak
 lda streak
 cmp #3
 bcc @base
 lda #0
 sta streak
 lda chain
 clc
 adc #1
 sta btime
@base:
 ldy kind,x
 lda points,y
 pha
 lda hundreds,y
 tay
 pla
@score:
 jsr award
 lda maze
 beq :+
 rts
: lda #8
 jsr effect
 rts
blastsize:
 ldy fuse
 lda radii,y
 beq :+
 clc
 adc power
: sta radius
 ldx #3
@ray:
 lda bx
 sta cx
 lda by
 sta cy
 lda #0
 sta lim,x
@extend:
 lda lim,x
 cmp radius
 bcs @next
 lda cx
 clc
 adc vx,x
 clc
 adc vx,x
 sta cx
 lda cy
 clc
 adc vy,x
 clc
 adc vy,x
 sta cy
 jsr blastloc
 ldy #0
 lda (scr),y
 bne @next
 cpx #2
 bcs :+
 iny
 bne @other
: ldy #26
@other:
 lda (scr),y
 bne @next
 inc lim,x
 jmp @extend
@next:
 dex
 bpl @ray
 rts
radii: .byte 0,0,0,1,1,2,2,3,3,2,2,1,1,0,0
blastloc:
 lda cy
 lsr
 cpx #0
 bne :+
 clc
 adc #1
: tay
 lda cx
 lsr
 cpx #3
 bne :+
 clc
 adc #1
: jmp locate
burning:
 lda bx
 sta cx
 lda by
 sta cy
 jsr distance
 lda distx
 cmp #3
 bcs @horizontal
 ldy #0
 lda yy,x
 cmp by
 bcs :+
 iny
: lda disty
 jmp @range
@horizontal:
 lda disty
 cmp #3
 bcs @safe
 ldy #2
 lda xx,x
 cmp bx
 bcc :+
 iny
: lda distx
@range:
 sec
 sbc #3
 bcc @yes
 lsr
 cmp lim,y
 bcc @yes
@safe:
 clc
 rts
@yes:
 sec
 rts
bombpaint:
 lda bx
 lsr
 pha
 lda by
 lsr
 tay
 pla
 jsr locate
 ldy fuse
 cpy #15
 bcc :+
 lda #6
 jmp paintpose
: lda radii,y
 bne @explode
 lda #7
 cpy #3
 bcs :+
 lda #45
: jmp paintpose
@explode:
 tya
 lsr
 tay
 lda cores,y
 jsr paintpose
 ldx #3
@arm:
 lda bx
 sta cx
 lda by
 sta cy
 lda lim,x
 sta count
 beq @next
@strip:
 lda cx
 clc
 adc vx,x
 clc
 adc vx,x
 sta cx
 lda cy
 clc
 adc vy,x
 clc
 adc vy,x
 sta cy
 jsr blastloc
 ldy fuse
 tya
 lsr
 tay
 lda count
 cmp #1
 beq @edge
 lda inner,y
 jmp @piece
@edge:
 lda outer,y
@piece:
 clc
 adc arms,x
 jsr paintpose
 dec count
 bne @strip
@next:
 dex
 bpl @arm
 rts
cores: .byte 45,40,31,22,22,13,8,7
outer: .byte 0,41,36,27,27,18,9,0
inner: .byte 0,41,32,23,23,14,9,0
arms: .byte 3,2,0,1
render:
 lda mode
 cmp #3
 bne @world
 jsr _move_shot
@world:
 lda fuse
 beq :+
 jsr bombpaint
: ldx #8
@missile:
 lda xx,x
 beq @next
 jsr pos
 ldy dd,x
 lda rockets,y
 sta tmp
 lda xx,x
 ora yy,x
 and #1
 beq :+
 lda split,y
 sta tmp
: lda tmp
 jsr paintpose
@next:
 dex
 cpx #4
 bne @missile
@foe:
 lda xx,x
 beq @skip
 jsr pos
 lda hit,x
 beq @live
 ldy kind,x
 lda splats,y
 jsr paintpose
 dec hit,x
 bne @skip
 lda #0
 sta xx,x
 jmp @skip
@live:
 ldy kind,x
 lda normals,y
 sta tmp
 lda xx,x
 and #1
 beq :+
 lda horiz,y
 sta tmp
: lda yy,x
 and #1
 beq :+
 lda vert,y
 sta tmp
: lda tmp
 jsr paintpose
@skip:
 dex
 bne @foe
 lda bonus
 beq @player
 ldx #9
 jsr pos
 ldx bonus
 lda bcolors-1,x
 sta hue
 dex
 txa
 asl
 asl
 asl
 sta tmp
 lda xx+9
 eor yy+9
 asl
 and #4
 ora tmp
 tax
 lda #0
 sta count
@special:
 ldy count
 lda quad,y
 tay
 jsr savecell
 lda bonuspic,x
 sta (scr),y
 lda hue
 sta (ink),y
 inx
 inc count
 lda count
 cmp #4
 bne @special
@player:
 lda mode
 cmp #7
 bne :+
 lda timer
 and #4
 beq @done
: ldx #0
 jsr pos
 lda mode
 cmp #4
 bne @alive
 lda timer
 beq @done
 sec
 sbc #1
 lsr
 lsr
 lsr
 lsr
 eor #3
 cmp #3
 beq @done
 clc
 adc #82
 jmp paintpose
@alive:
 lda dd
 sta tmp
 lda xx
 ora yy
 and #1
 asl
 asl
 ora tmp
 sta tmp
 lda maze
 asl
 asl
 asl
 ora tmp
 tay
 lda men,y
 jmp paintpose
@done: rts
men: .byte 65,55,48,47,64,56,49,54,2,74,3,46,80,75,4,73
normals: .byte 1,68,76
horiz: .byte 58,72,77
vert: .byte 61,69,78
splats: .byte 63,79,81
rockets: .byte 62,71,57,67
split: .byte 60,70,59,66
bcolors: .byte 5,3,4
digits: .byte 13,30,214,215,216,31,25,217,218,29
edge: .byte 60,61,64,64,62,63
bugs: .byte 138,139,140,141
lifeicon: .byte 113,117,115,118
flagicon: .byte 219,220
bonuspic: .byte 124,125,126,127,128,129,130,131,221,222,223,224,225,226,227,228,229,230,231,232,233,234,235,236
brand: .byte 0,33,0,1,34,35,1,0,36,37,38,39,40,0,41,42,43,44,0,0,0,0,0,0,0,45,4,45,46,0,47,48,49,47,50,51,52,48,35,4,35,4,0,0
logo: .byte 0,0,53,54,55,56,57,58,59,0,0,0
wallpair: .byte 60,61,62,63
bigwall: .byte 60,64,64,61,62,64,64,63
solidgate: .byte 60,64,64,61,62,64,64,63
opengate: .byte 190,86,87,191,192,90,91,193
toptxt: .byte 30,237,16,0,0,0,0,0,0,0,0,0,0,238,11,255
inserttxt: .byte 16,237,19,238,0,19,12,15,8,12,0,239,237,12,12,20,240,255
solotxt: .byte 30,0,16,241,15,242,9,8,0,20,240,241,242,255
extratxt: .byte 30,19,12,0,239,20,240,237,19,0,0,0,218,13,13,13,0,16,12,19,255
extra2txt: .byte 15,240,10,0,9,144,9,8,242,0,0,215,13,13,13,13,0,16,12,19,255
credittxt: .byte 7,8,9,10,11,12,0,0,255
onetxt: .byte 16,241,15,242,9,8,0,20,240,9,255
gotxt: .byte 8,9,15,10,242,255
overtxt: .byte 142,15,143,9,0,20,144,9,8,255
clearmsgtxt: .byte 8,20,237,240,10,0,7,241,9,15,8,255
morechars:
.byte 62,99,7,30,60,112,127,0
.byte 63,6,12,30,3,99,62,0
.byte 14,30,54,102,127,6,6,0
.byte 127,99,6,12,24,24,24,0
.byte 60,98,114,60,79,67,62,0
.byte 0,0,0,192,240,252,255,252
.byte 240,192,128,128,128,128,128,128
.byte 7,31,63,39,67,91,91,103
.byte 128,224,240,144,8,104,104,152
.byte 255,255,99,115,57,28,12,61
.byte 252,252,48,156,206,231,99,239
.byte 1,7,15,9,22,22,16,25
.byte 224,248,252,228,218,218,194,230
.byte 63,63,12,28,25,57,49,247
.byte 255,255,99,231,206,140,140,188
.byte 124,252,240,240,252,124,120,56
.byte 62,63,15,15,63,62,30,28
.byte 30,30,7,13,125,253,255,56
.byte 120,120,224,176,190,191,255,28
.byte 31,63,60,60,63,31,30,14
.byte 248,252,60,60,252,248,120,112
.byte 7,29,125,253,255,24,24,56
.byte 224,184,190,191,255,24,24,28
.byte 99,99,99,99,99,99,62,0
.byte 99,99,99,127,99,99,99,0
.byte 126,99,99,126,99,99,126,0
.byte 99,115,123,127,111,103,99,0
.byte 48,48,48,48,48,48,63,0
.byte 51,51,51,30,12,12,12,0
moreend:
; Divider events from the 8080 attract and gameplay traces.
effect:
 sta snd
 asl
 tax
 lda sounds-2,x
 sta fxp
 lda sounds-1,x
 sta fxp+1
 lda #1
 sta spos
 rts
audioframe:
 lda mode
 cmp #6
 beq @advance
 cmp #2
 beq @ready
 cmp #3
 beq @play
 jmp @sfx
@ready:
 lda music
 bne @advance
 lda #<intro
 sta notes
 lda #>intro
 sta notes+1
 lda #1
 sta music
 sta beat
 jmp @advance
@play:
 ldx #1
 lda bonus
 beq :+
 inx
: cpx music
 beq @advance
 ldy #1
 lda music
 bne @load
 cpx #2
 beq @load
 ldy #90
@load:
 stx music
 sty beat
 cpx #2
 beq @call
 lda #<bgm
 sta notes
 lda #>bgm
 jmp @ptr
@call:
 lda #<callSong
 sta notes
 lda #>callSong
@ptr:
 sta notes+1
@advance:
 lda beat
 beq @sfx
 dec beat
 bne @sfx
 ldy #0
 lda (notes),y
 bne @note
 lda mode
 cmp #3
 bne @rest
 ldx music
 ldy #1
 bne @load
@note:
 sta beat
 lda mode
 cmp #3
 bne :+
 lda bonus
 bne :+
 lda remaining
 cmp #3
 bcs :+
 lsr beat
 inc beat
: iny
 lda (notes),y
 ldx mode
 cpx #6
 bne :+
 sta $900c
 jmp @advancePtr
: sta $900a
@advancePtr:
 clc
 lda notes
 adc #2
 sta notes
 bcc @sfx
 inc notes+1
 jmp @sfx
@rest:
 lda #0
 sta $900a
 sta $900c
@sfx:
 lda snd
 beq @plain
 dec spos
 bne @done
 ldy #0
 lda (fxp),y
 beq @end
 sta spos
 ldx #0
@write:
 iny
 lda (fxp),y
 sta $900b,x
 inx
 cpx #4
 bne @write
 lda fxp
 clc
 adc #5
 sta fxp
 bcc @done
 inc fxp+1
@done:
 rts
@end:
 sta snd
 sta $900b
 sta $900c
 sta $900d
@plain:
 lda #6
 sta $900e
 rts
sounds: .word gun,beep,boom,bonusfx,warpfx,deathfx,roundfx,hitfx,coinfx
.ifdef PAL
fanfare:
.byte 15,228,2,0,12,224,4,223,14,218,2,0,12,214,4,212,14,206,2,0,14,212,4,214,14,223,2,0,14,214,2,0,14,218,2,0,12,223,4,224,14,228,2,0,12,224,4,223,10,218,6,0,10,200,6,0,15,206,0
intro:
.byte 10,214,10,224,10,216,10,226,10,218,8,228,2,0,8,228,2,0,10,200,10,214,10,224,10,216,10,226,10,218,10,224,10,229,10,233,30,234,1,212,1,230,1,228,1,224,1,222,1,218,30,214,1,0,0
bgm:
.byte 9,212,8,214,8,0,8,222,8,224,8,0,8,216,8,218,8,0,8,226,8,228,9,0,0
gun:
.byte 3,0,197,242,10,4,0,197,236,7,0
beep:
.byte 4,0,220,0,9,4,0,220,0,6,4,0,220,0,3,0
boom:
.byte 2,207,0,252,15,2,183,0,248,14,3,150,0,244,12,3,0,0,239,11,4,0,0,242,9,5,0,0,234,7,6,0,0,226,5,7,0,0,218,3,8,0,0,203,1,0
bonusfx:
.byte 2,0,210,0,9,1,0,212,0,9,1,0,214,0,9,1,0,216,0,9,1,0,218,0,9,1,0,220,0,9,1,0,223,0,9,1,0,224,0,9,1,0,214,0,9,1,0,216,0,9,1,0,218,0,9,1,0,220,0,9,1,0,223,0,9,1,0,224,0,9,1,0,226,0,9,1,0,228,0,9,1,0,218,0,9,1,0,220,0,9,1,0,223,0,9,1,0,224,0,9,1,0,226,0,9,1,0,228,0,9,1,0,229,0,9,1,0,230,0,9,1,0,228,0,9,1,0,224,0,9,1,0,220,0,9,1,0,216,0,9,1,0,212,0,9,0
warpfx:
.byte 6,206,0,0,8,5,200,0,0,8,5,190,0,0,8,5,206,0,0,8,5,203,0,0,8,5,190,0,0,8,5,177,0,0,8,5,190,0,0,8,5,182,0,0,8,5,173,0,0,8,5,206,0,0,8,5,182,0,0,8,5,177,0,0,8,0
deathfx:
.byte 3,0,228,0,8,1,0,226,0,8,1,0,224,0,8,1,0,223,0,8,1,0,220,0,8,1,0,218,0,8,1,0,216,0,8,1,0,214,0,8,2,0,220,0,8,1,0,212,0,8,1,0,216,0,8,1,0,214,0,8,1,0,212,0,8,1,0,210,0,8,1,0,206,0,8,2,0,212,0,8,1,0,210,0,8,1,0,206,0,8,1,0,203,0,8,1,0,200,0,8,1,0,197,0,8,4,0,193,0,8,12,0,0,0,8,0
roundfx:
.byte 10,173,0,0,9,10,193,0,0,9,10,177,0,0,9,10,197,0,0,9,10,182,0,0,9,8,200,0,0,9,2,0,0,0,9,8,200,0,0,9,2,0,0,0,9,10,145,0,0,9,0
hitfx:
.byte 3,0,173,0,9,2,0,181,0,9,2,0,190,0,9,2,0,173,0,9,2,0,181,0,9,1,0,190,0,9,0
coinfx:
.byte 2,0,238,0,13,2,0,238,0,11,3,0,238,0,9,3,0,238,0,7,4,0,238,0,5,5,0,238,0,4,6,0,238,0,2,9,0,238,0,1,0
.else
fanfare:
.byte 15,230,2,0,12,226,4,225,14,221,2,0,12,217,4,215,14,210,2,0,14,215,4,217,14,225,2,0,14,217,2,0,14,221,2,0,12,225,4,226,14,230,2,0,12,226,4,225,10,221,6,0,10,204,6,0,15,210,0
intro:
.byte 10,217,10,226,10,219,10,228,10,221,8,230,2,0,8,230,2,0,10,204,10,217,10,226,10,219,10,228,10,221,10,226,10,231,10,235,30,236,1,215,1,232,1,230,1,226,1,225,1,221,30,217,1,0,0
bgm:
.byte 9,215,8,217,8,0,8,225,8,226,8,0,8,219,8,221,8,0,8,228,8,230,9,0,0
gun:
.byte 3,0,202,242,10,4,0,202,236,7,0
beep:
.byte 4,0,223,0,9,4,0,223,0,6,4,0,223,0,3,0
boom:
.byte 2,207,0,252,15,2,183,0,248,14,3,150,0,244,12,3,0,0,239,11,4,0,0,242,9,5,0,0,234,7,6,0,0,226,5,7,0,0,218,3,8,0,0,203,1,0
bonusfx:
.byte 2,0,213,0,9,1,0,215,0,9,1,0,217,0,9,1,0,219,0,9,1,0,221,0,9,1,0,223,0,9,1,0,225,0,9,1,0,226,0,9,1,0,217,0,9,1,0,219,0,9,1,0,221,0,9,1,0,223,0,9,1,0,225,0,9,1,0,226,0,9,1,0,228,0,9,1,0,230,0,9,1,0,221,0,9,1,0,223,0,9,1,0,225,0,9,1,0,226,0,9,1,0,228,0,9,1,0,230,0,9,1,0,231,0,9,1,0,232,0,9,1,0,230,0,9,1,0,226,0,9,1,0,223,0,9,1,0,219,0,9,1,0,215,0,9,0
warpfx:
.byte 6,210,0,0,8,5,204,0,0,8,5,195,0,0,8,5,210,0,0,8,5,207,0,0,8,5,195,0,0,8,5,183,0,0,8,5,195,0,0,8,5,187,0,0,8,5,179,0,0,8,5,210,0,0,8,5,187,0,0,8,5,183,0,0,8,0
deathfx:
.byte 3,0,230,0,8,1,0,228,0,8,1,0,226,0,8,1,0,225,0,8,1,0,223,0,8,1,0,221,0,8,1,0,219,0,8,1,0,217,0,8,2,0,223,0,8,1,0,215,0,8,1,0,219,0,8,1,0,217,0,8,1,0,215,0,8,1,0,213,0,8,1,0,210,0,8,2,0,215,0,8,1,0,213,0,8,1,0,210,0,8,1,0,207,0,8,1,0,204,0,8,1,0,202,0,8,4,0,198,0,8,12,0,0,0,8,0
roundfx:
.byte 10,179,0,0,9,10,198,0,0,9,10,183,0,0,9,10,202,0,0,9,10,187,0,0,9,8,204,0,0,9,2,0,0,0,9,8,204,0,0,9,2,0,0,0,9,10,154,0,0,9,0
hitfx:
.byte 3,0,179,0,9,2,0,187,0,9,2,0,195,0,9,2,0,179,0,9,2,0,187,0,9,1,0,195,0,9,0
coinfx:
.byte 2,0,239,0,13,2,0,239,0,11,3,0,239,0,9,3,0,239,0,7,4,0,239,0,5,5,0,239,0,4,6,0,239,0,2,9,0,239,0,1,0
.endif

extraDemo:
 jsr newgame
 inc variant
 lda variant
 and #1
 sta maze
 lda #24
 sta demo
 jsr startfield
 lda #1
 ldx #0
 rts

showHigh:
 lda SCREEN+41
 cmp #5
 bne @end
 lda high
 ora high+1
 ora high+2
 beq @end
 ldx #2
 ldy #0
: lda high,x
 jsr pair
 lda tmp
 sta SCREEN+44,y
 lda val
 sta SCREEN+45,y
 lda #1
 sta COLOR+44,y
 sta COLOR+45,y
 iny
 iny
 dex
 bpl :-
@end:
 rts

callSong:
.ifdef PAL
 .byte 3,245,2,246,2,248,2,249,2,248,2,246,2,244,2,241,1,0,0
.else
 .byte 3,246,2,247,2,248,2,249,2,249,2,247,2,245,2,242,1,0,0
.endif

steer:
 lda maze
 bne @hunt
 lda round
 cmp #2
 bcs @hunt
 lda oldx
 sec
 sbc #2
 sta lim+2
 lda #46
 sec
 sbc oldx
 sta lim+3
 lda oldy
 sec
 sbc #6
 sta lim+1
 lda #38
 sec
 sbc oldy
 sta lim
 ldy oldd
 lda lim,y
 pha
 lda bend,y
 tay
 pla
 sec
 sbc lim,y
 cmp #4
 bne @done
 sty trydir
@done:
 rts
@hunt:
 lda oldy
 and #7
 cmp #6
 bne @done
 lda oldx
 cmp #24
 bcc :+
 eor #4
: and #7
 cmp #2
 bne @done
 jsr random
 and #3
 beq @done
 jmp aim
bend: .byte 3,2,0,1
