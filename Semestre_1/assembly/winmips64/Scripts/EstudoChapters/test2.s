.data
CR:   .word32 0x10000
DR:   .word32 0x10008
NUM1: .word32 23
NUM2: .word32 12
NUM3: .word32 -34

.code

    lwu r1, CR(r0)         
	lwu r2, DR(r0)    
