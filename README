MusicalPi - Sheet music display

![InUse](https://photos.smugmug.com/photos/i-ks2RcGq/0/MCk9cdPZmZzzRgkgMQkJKBS6NvGH5M9mVndmGJXbT/X3/i-ks2RcGq-X3.jpg)

This project is a Calibre-integrated, music display designed for a touch screen. It
was originally written for the Raspberry Pi (3B) but due to performance of PDF rendering
I migrated onto the Z83 (Intel Atom) platform in October 2018, and then to an Intel NUC
in 2023. I am keeping the name because I liked it and there's just no interesting icon
for "Z83" or "Nuc". 

It is written in Qt6 (version 6.4.2 as of December 2026), using Qt and Poppler from
the Ubuntu 24.04 LTS distribution. MidiFile is built from upstream source and linked
statically. No custom versions of these libraries are required.

The software is licensed for use under the GNU GPLv3 license; Qt is separately
licensed as described in its distribution, as are Poppler and MidiFile as described. It
is copyrighted by Linwood Ferguson with individual module publish dates as noted.

This software is provided without any warranty or support, though I welcome comments
and contributions.

Please refer to the Wiki on Github for installation and setup instructions:
https://github.com/Linwood-F/MusicalPi/wiki

The old Raspberry Pi and Z83 installation instructions are preserved in the Wiki for
historical reference. The current build has been tested on Ubuntu 24.04.5 on the NUC
and a Hyper-V development VM, not on the Raspberry Pi or Z83.

Music is stored as PDFs in the Calibre eBook software, and you must make the Calibre
library database visible to this program directly - this does NOT use the Calibre server
but accesses the SQLite database directly. The Calibre library could be on the MusicalPi
as well, and you could use it for everything. I prefer to keep my library on a
separate server. The library path is configurable in the program's settings. 

Playlists can be maintained, for example to save music being practiced by individual(s).
They are just a named group of music. A given song can be in more than one playlist (or
none). You create a playlist by selecting a song first, and using the playlist button.

Poppler is used for rendering the PDF documents. No changes were made in Poppler.

ALSA is used for MIDI playback if your piano is capable of accepting MIDI input.

Additional information will be added to the Wiki on Github as available.

Linwood Ferguson
