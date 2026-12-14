# HTTP Server from Scratch
This is a custom HTTP server that I written in scratch in C. 

## Setup
Building the project requires CMake.  

### Nix
If you have Nix package manager or use NixOS, run the following command in the project directory to install the needed dependencies in a shell environment. 

```
nix develop
```

## Building Project
Once the dependencies are installed, To build the project in the specified build directory, run the following command:
```
cmake -B path/to/build
cmake --build path/to/build
```

Once the project is built, you can run the resulting executable, http_server, in the build directory. Optionally, you can pass in the relative/absolute path of the directory containing the static files to serve to client. 
```
./http_server path/to/static
``` 