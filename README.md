# VMProtect Static Devirt Sample
<img width="100%" alt="520c36ffe5388a1d6f841e98fd684816" src="https://github.com/user-attachments/assets/06533fe5-c9b6-4f5b-af01-51f2453ddf75" />

Original VMP sections are retained in this showcase binary cause I forgot to tell it cleanup :P

The recovered function looks different from the original F5 output, but the logic is equivalent: all three binaries produce byte-identical output. The original looks shorter because MSVC /O2 passes arguments through registers and keeps state_blend as a separate call; the recovered version inlines that call chain and still has some leftover byte-width expressions from VMP, which we are still working on simplifying.

Comparing against the source code shows the recovered logic is semantically identical. You can also download the three executables and run them yourself: with the same input, the recovered binary produces exactly the same output as the original and the protected version.

for more detailed information,see https://rhine-lab.net/post?p=vmp39-devirt-notes or https://originite.org/post?p=vmp39-devirt-notes

| Original | Recovered |
|:---:|:---:|
| <img width="262" height="142" alt="Original" src="https://github.com/user-attachments/assets/0ffabc28-5e26-4041-86fa-8233cbae257b" />| <img width="473" height="422" alt="Recovered" src="https://github.com/user-attachments/assets/d01bb0e2-d530-4ba3-8a50-a90617eae812" />|
