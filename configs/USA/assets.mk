# Embedded assets: output, verified vanilla source, offset, size. Overrides take priority.
$(eval $(call extract,assets/stag1100/card_icon1.tim,dumps/disc/AAA/3.PRO/STAG1100.PRO,0x4ED0,0xC0))
$(eval $(call extract,assets/stag1100/card_icon2.tim,dumps/disc/AAA/3.PRO/STAG1100.PRO,0x4F90,0xC0))
$(eval $(call extract,assets/stag1100/card_icon3.tim,dumps/disc/AAA/3.PRO/STAG1100.PRO,0x5050,0xC0))
$(eval $(call extract,assets/stag0000/font_glyphs.bin,dumps/disc/AAA/3.PRO/STAG0000.PRO,0x5770,0x200))
$(eval $(call extract,assets/stag1000/vlc_table_packed.bin,dumps/disc/AAA/3.PRO/STAG1000.PRO,0x2078,0xE10))
$(eval $(call extract,assets/main/cd_file_lba.bin,dumps/disc/SLUS_011.93,0x33F94,0x396C))
$(eval $(call extract,assets/main/cd_file_sectors.bin,dumps/disc/SLUS_011.93,0x37900,0x1CB6))
$(eval $(call extract,assets/main/boot.tim,dumps/disc/SLUS_011.93,0x53B60,0x4B014))
