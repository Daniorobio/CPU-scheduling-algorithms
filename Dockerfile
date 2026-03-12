FROM japeto/so-tools:latest

WORKDIR /app

COPY . .

RUN make

ENTRYPOINT ["./menu"]