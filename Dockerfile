# docker build -t team-001-29/the_arena .
# docker run --rm -p 8081:8081 team-001-29/the_arena

FROM ubuntu:22.04 AS build

RUN groupdel dialout

ENV DEBIAN_FRONTEND=noninteractive
ENV npm_config_yes=true

RUN apt-get update && apt-get install -y \
    build-essential \
    gdb \
    libssl-dev \
    zlib1g-dev \
    dos2unix \
    rsync \
    doxygen \
    graphviz \
    libc6-dbg \
    libcap-dev \
    valgrind \
    git \
    cmake \
    wget \
    zip \
    nodejs \
    npm \
    libcurl4-openssl-dev

WORKDIR /home/user/repo

COPY . .

RUN make
RUN make docs \
  && rm -f apps/web-app/web/docs/Doxyfile

FROM ubuntu:22.04

ENV DEBIAN_FRONTEND=noninteractive

RUN apt-get update && apt-get install -y \
    libcap2 \
    libcurl4 \
    libssl3 \
    zlib1g \
  && rm -rf /var/lib/apt/lists/*

WORKDIR /app

COPY --from=build /home/user/repo/build/bin/web-app ./build/bin/web-app
COPY --from=build /home/user/repo/build/bin/terrain ./build/bin/terrain
COPY --from=build /home/user/repo/apps/web-app/web ./apps/web-app/web
COPY --from=build /home/user/repo/data ./data

EXPOSE 8081

ENTRYPOINT ["./build/bin/web-app", "8081", "apps/web-app/web"]
CMD ["data/scenes/default.json"]
