# Use an official lightweight Ubuntu base
FROM ubuntu:22.04

# Install dependencies: g++, cmake, and make
RUN apt-get update && apt-get install -y \
    g++ \
    cmake \
    make \
    && rm -rf /var/lib/apt/lists/*

# Set working directory
WORKDIR /app

# Copy project files into container
COPY . .

# Create build directory and build the project
RUN mkdir -p build && cd build && cmake .. && make

# Set default entrypoint to our REPL CLI
WORKDIR /app/build
ENTRYPOINT ["./cpp-playground"]
