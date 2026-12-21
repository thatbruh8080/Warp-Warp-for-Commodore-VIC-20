.export __STARTUP__ : absolute = 1
.import _main
.importzp c_sp
.export _start_scene,_sync_video,_next_cue,_sound_tick
.segment "HEADER"
.word reset,reset
.byte $41,$30,$c3,$c2,$cd
.segment "ZEROPAGE"
stream: .res 2
scr: .res 2
ink: .res 2
saved: .res 1
base: .res 2
changes: .res 1
hi: .res 1
shape: .res 2
tone: .res 2
hold: .res 1
delay: .res 1
num: .res 1
paint: .res 1
; Only the scripted movie uses old. Gameplay initializes its bomb
; slots in resetactors and _start_scene clears old on the way back.
old:
timers: .res 4
xBomb: .res 4
yBomb: .res 4
charge: .res 4
victims: .res 4
initial: .res 4
reach: .res 16
slot: .res 1
.res 3
.assert *-old = 44, error, "movie buffer must be 44 bytes"
depth: .res 1
flags: .res 1
mask: .res 1
shot: .res 5
last: .res 2
.segment "CODE"
reset:
 sei
 cld
 ldx #$ff
 txs
 lda #$7f
 sta $911e
 sta $912e
 lda #0
 sta $9002
 sta $9003
 sta $900a
 sta $900b
 sta $900c
 sta $900d
 lda #8
 sta $900f
 ldy #0
 ; Expand the character set once. Negative tokens copy earlier rows.
 lda #<chars
 sta stream
 lda #>chars
 sta stream+1
 lda #$10
 sta scr+1
 lda #0
 sta scr
 jsr unpack
 lda #<soundpack
 sta stream
 lda #>soundpack
 sta stream+1
 lda #<audio
 sta scr
 lda #>audio
 sta scr+1
 jsr unpack
 jmp ready
unpack:
@token:
 jsr fetch
 tax
 beq @done
 bpl @raw
 and #127
 tax
 jsr fetch
 eor #255
 sec
 adc scr
 sta base
 lda scr+1
 sbc #0
 sta base+1
@copy:
 ldy #0
 lda (base),y
 inc base
 bne :+
 inc base+1
: jsr putrow
 bne @copy
 beq @token
@raw:
 jsr fetch
 jsr putrow
 bne @raw
 beq @token
@done: rts
ready:
 lda #0
 sta $1c00,x
 sta $1d00,x
 sta $1d90,x
 sta $9400,x
 sta $9500,x
 sta $9600,x
 sta $9700,x
 inx
 bne ready
 stx c_sp
 lda #$1c
 sta c_sp+1
.ifdef NTSC
 lda #0
 sta $9000
 lda #22
.else
 lda #8
 sta $9000
 lda #35
.endif
 sta $9001
 lda #$fc
 sta $9005
 lda #26
 sta $9002
 lda #50
 sta $9003
 ; VIA2 T2 counts CPU cycles while a busy frame is being drawn.
 lda $912b
 and #$df
 sta $912b
 lda #255
 sta $9129
 jsr initgame
 jmp _main

putrow:
 sta (scr),y
 inc scr
 bne :+
 inc scr+1
: dex
 rts

_sync_video:
 ; If the redraw ran past the next raster sync, do the light
 ; input/audio tick now. The following tick syncs normally.
 lda $912d
 and #$20
 beq @wait
 lda #255
 sta $9129
 rts
@wait:
.ifdef NTSC
 frameCycles = 65*261
 ldx #78
.else
 frameCycles = 71*312
 ldx #120
.endif
: cpx $9004
 bcc :-
: cpx $9004
 bcs :-
 lda #<(frameCycles-32)
 sta $9128
 lda #>(frameCycles-32)
 sta $9129
 rts
_start_scene:
 lda #1
 ldx #24
: sta COLOR,x
 dex
 bne :-
 jsr hud
 lda #<movie
 sta stream
 lda #>movie
 sta stream+1
 lda #<audio
 sta tone
 lda #>audio
 sta tone+1
 lda #1
 sta hold
 lda #0
 sta num
 sta saved
 sta depth
 ldx #43
: sta old,x
 dex
 bpl :-
 sta last+1
 sta shot+4
 rts
_sound_tick:
 lda hold
 beq @end
 dec hold
 bne @end
 ldy #0
 lda (tone),y
 sta mask
 and #31
 sta hold
 beq @end
 lda mask
 lsr
 lsr
 lsr
 lsr
 lsr
 cmp #7
 bne :+
 iny
 lda (tone),y
: sta hold
 ldx #0
@write:
 lsr mask
 bcc :+
 iny
 lda (tone),y
 sta $900a,x
: inx
 cpx #5
 bne @write
 iny
 tya
 clc
 adc tone
 sta tone
 bcc @end
 inc tone+1
@end:
 rts

fetch:
 ldy #0
 lda (stream),y
 inc stream
 bne :+
 inc stream+1
: rts

; Expand left branches immediately. Save the right branches in page 2.
read:
 ldy depth
 beq @new
 dec depth
 lda $01ff,y
 jmp @descend
@new:
 jsr fetch
 cmp #255
 bne @descend
 jsr fetch
 cmp #0
 rts
@descend:
 tay
 cmp #LITS
 bcc @literal
 lda right-LITS,y
 sty mask
 ldy depth
 sta $0200,y
 inc depth
 ldy mask
 lda left,y
 jmp @descend
@literal:
 lda left,y
 rts

 ; Actor offsets are relative to the first open row ($1C4E).
point:
 sta scr
 sta ink
 lda #$1c
 adc #0
 sta scr+1
 eor #$88
 sta ink+1
 rts

_next_cue:
 jsr read
 bne :+
 jsr wipe
 lda #0
 tax
 rts
: sta delay
 jsr read
 sta flags
 jsr undosprites
 jmp patch
undosprites:
 ; Undo the previous cell writes in reverse, including overlaps.
 ldx saved
 beq clean
erase:
 dex
 lda $1800,x
 sta scr
 sta ink
 lda $1900,x
 sta scr+1
 eor #$88
 sta ink+1
 ldy #0
 lda $1a00,x
 sta (scr),y
 lda $0300,x
 sta (ink),y
 cpx #0
 bne erase
 stx saved
clean: rts
patch:
 bit flags
 bvc draw
@span:
 jsr read
 sta paint
 jsr read
 bmi draw
 pha
 and #3
 ora #$1c
 sta scr+1
 eor #$88
 sta ink+1
 pla
 lsr
 lsr
 sta shape
 lda paint
 sta scr
 sta ink
 jsr read
 tax
 lda #0
 sta paint
@cells:
 lda shape
 beq :+
 jsr read
: ldy scr+1
 cpy #$1c
 bne @store
 pha
 lda scr
 clc
 adc paint
 bcs @keep
 cmp #26
 bcc @keep
 cmp #52
 bcs @keep
 pla
 beq @store
 cmp #7
 bcc @skip
 bcs @store
@keep:
 pla
 bcc @skip
@store:
 ldy paint
 sta (scr),y
 lda shape
 sta (ink),y
@skip:
 inc paint
 dex
 bne @cells
 jmp @span
draw:
 lda flags
 bpl @ready
 ldx #0
@spawn:
 jsr read
 sta shot,x
 inx
 cpx #5
 bne @spawn
@ready:
 lda flags
 and #63
 sta num
 bne :+
 jmp finish
:
 jsr read
 sta changes
 ldx #0
@object:
 sec
 ror changes
 bcc @same
 jsr read
 cmp #255
 beq @raw
 tay
 lda dh,y
 sta hi
 lda dl,y
 jmp @add
@raw:
 jsr read
 pha
 jsr read
 sta hi
 pla
@add:
 clc
 adc old,x
 sta old,x
 lda old+1,x
 adc hi
 sta old+1,x
@same:
 inx
 inx
 cpx num
 bne @object
 jsr moviecast
finish:
 lda delay
 ldx #0
 rts
paintpose:
 asl
 tay
 lda poses+1,y
 sta shape
 lda poses,y
 and #7
 sta paint
 lda poses,y
 lsr
 lsr
 lsr
 sta shape+1
 stx base+1
 ldx saved
@cell:
 ldy shape+1
 lda offsets,y
 bmi @end
 tay
 clc
 adc scr
 sta $1800,x
 lda scr+1
 adc #0
 sta $1900,x
 lda (scr),y
 sta $1a00,x
 lda (ink),y
 sta $0300,x
 inx
 sty base
 ldy shape
 lda patterns,y
 ldy base
 sta (scr),y
 lda paint
 sta (ink),y
 inc shape
 inc shape+1
 bne @cell
@end:
 stx saved
 ldx base+1
 rts
savecell:
 stx base+1
 ldx saved
 clc
 adc scr
 sta $1800,x
 lda scr+1
 adc #0
 sta $1900,x
 lda (scr),y
 sta $1a00,x
 lda (ink),y
 sta $0300,x
 inc saved
 ldx base+1
 rts
.segment "RODATA"
audio = $1e90
soundpack:
.ifdef NTSC
.include "ntsc.inc"
.else
.include "pal.inc"
.endif
.segment "RODATA"
.include "scenes.inc"
.segment "CODE"
.export _erase_shot,_move_shot
; Reserve character 255 for a 4x4 shot, redrawn independently of the cast.
.segment "PLAY"
_erase_shot:
 lda last+1
 beq :+
 ldy #0
 tya
 sta (last),y
 sta last+1
: rts
_move_shot:
 lda shot+4
 beq endshot
 dec shot+4
 lda shot
 cmp #8
 bcc stopshot
 cmp #199
 bcs stopshot
 lsr
 lsr
 lsr
 sta scr
 lda #0
 sta scr+1
 lda shot+1
 cmp #24
 bcc stopshot
 cmp #167
 bcs stopshot
 lsr
 lsr
 lsr
 tax
 lda scr
 clc
 adc rowlo,x
 sta scr
 lda rowhi,x
 adc #0
 sta scr+1
 ldy #0
 lda (scr),y
 beq freecell
stopshot:
 lda #0
 sta shot+4
endshot:
 rts
freecell:
 ldx #7
 lda #0
: sta $17f8,x
 dex
 bpl :-
 lda shot
 and #7
 tax
 lda shot+1
 and #7
 tay
 cpy #5
 bcc :+
 ldy #4
: lda dots,x
 sta $17f8,y
 sta $17f9,y
 sta $17fa,y
 sta $17fb,y
 lda scr
 sta last
 lda scr+1
 sta last+1
 ldy #0
 lda #255
 sta (scr),y
 lda scr+1
 eor #$88
 sta scr+1
 lda #1
 sta (scr),y
 clc
 lda shot
 adc shot+2
 sta shot
 clc
 lda shot+1
 adc shot+3
 sta shot+1
 rts
.segment "PLAY"
dots: .byte 240,120,60,30,15,15,15,15
rowlo:
.repeat 25,i
.byte <($1c00+26*i)
.endrepeat
rowhi:
.repeat 25,i
.byte >($1c00+26*i)
.endrepeat

; The ROM lets monsters cover bombs. Decode all actor records before painting.
moviecast:
 ldx #0
@back:
 jsr isbomb
 bcc :+
 jsr moviepose
: inx
 inx
 cpx num
 bne @back
 ldx #0
@front:
 jsr isbomb
 bcs :+
 jsr moviepose
: inx
 inx
 cpx num
 bne @front
 rts
isbomb:
 lda old+1,x
 lsr
 cmp #5
 bcc :+
 cmp #46
 bcs @no
 sec
: rts
@no:
 clc
 rts
moviepose:
 lda old+1,x
 lsr
 tay
 lda old,x
 jsr point
 clc
 lda scr
 adc #78
 sta scr
 sta ink
 bcc :+
 inc scr+1
 inc ink+1
: tya
 jmp paintpose

.include "game.inc"
