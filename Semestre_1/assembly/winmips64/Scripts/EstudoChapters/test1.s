.data
CR:   .word32 0x10000
DR:   .word32 0x10008
NUM1: .word32 23
NUM2: .word32 12
NUM3: .word32 -34

.code

    lwu r1, CR(r0)         
	lwu r2, DR(r0)    

    lw $a0, NUM1($zero)
    lw $a1, NUM2($zero)
    lw $a2, NUM3($zero)

    jal soma3
    halt

soma3:
    dadd $v0, $a0, $a1
    dadd $v0, $v0, $a2
    jr $ra
