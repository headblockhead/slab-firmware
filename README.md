# interchange-firmware

## Tasks

### build

```bash
mkdir -p build
cd build
cmake ..
cmake --build . -j $(nproc)
```

### clean

```bash
rm -rf build
mkdir build
```

### upload

requires: build

```bash
cp ./build/prototype/prototype.uf2 $(findmnt -S LABEL=RPI-RP2 -o TARGET -fn)
```
