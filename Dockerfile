FROM teeks99/clang-ubuntu:15

ARG RELEASE
ARG LAUNCHPAD_BUILD_ARCH
LABEL org.opencontainers.image.ref.name=ubuntu
LABEL org.opencontainers.image.version=23.04

RUN dpkg --configure -a
RUN apt update
RUN apt upgrade -y --autoremove
RUN apt-get install -y sudo --option=Dpkg::Options::=--force-confdef

RUN apt install -y --no-install-recommends python3 python3-pip python3-dev python3-psutil gcc git gdb make findutils bzip2 e2fsprogs

RUN ["mkdir", "eist24l08p04-exercise"]
WORKDIR /eist24l08p04-exercise
CMD ["make", "all"]