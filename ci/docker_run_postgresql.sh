#!/bin/bash

IMAGE="postgres:17"
if ! docker image inspect "$IMAGE" &>/dev/null; then
    echo "Pulling $IMAGE..."
    docker pull "$IMAGE"
fi

docker run -d --rm -e 'POSTGRES_PASSWORD=PassW0rd' -p 5432:5432 --name postgres_stdac "$IMAGE"