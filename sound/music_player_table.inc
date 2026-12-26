	.align 2
	.global gMPlayTable
gMPlayTable:
	music_player gMPlayInfo_BGM, sDecodingBuffer + 0x40, 10, 0
	music_player gMPlayInfo_SE1, sDecodingBuffer + 0x360, 3, 1
	music_player gMPlayInfo_SE2, sDecodingBuffer + 0x450, 9, 1
	music_player gMPlayInfo_SE3, sDecodingBuffer + 0x720, 1, 0
