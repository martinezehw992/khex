FROM alpine:3.21 AS builder
RUN apk add --no-cache build-base
WORKDIR /src
COPY src/main.c Makefile ./
RUN make

FROM alpine:3.21
COPY --from=builder /src/ksum /usr/local/bin/ksum
ENTRYPOINT ["ksum"]
