# Build
FROM gcc:14 AS builder
WORKDIR /chess

COPY include ./include
COPY source ./source
COPY CMakeLists.txt ./CMakeLists.txt
COPY build.sh ./build.sh

RUN apt update && apt install -y cmake
RUN ./build.sh

# Run
FROM debian:trixie-slim
COPY --from=builder /chess/build/chess /usr/local/bin/chess
CMD ["chess"]