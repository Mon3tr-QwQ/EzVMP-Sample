# VMProtect Static Devirt Sample
Original VMP sections are retained in this showcase binary cause I forgot to tell it cleanup :P

The recovered function looks different from the original F5 output, but the logic is equivalent: all three binaries produce byte-identical output. The original looks shorter because MSVC /O2 passes arguments through registers and keeps state_blend as a separate call; the recovered version inlines that call chain and still has some leftover byte-width expressions from VMP, which we are still working on simplifying.

for more detailed information,see https://rhine-lab.net/post?p=vmp39-devirt-notes or https://originite.org/post?p=vmp39-devirt-notes
