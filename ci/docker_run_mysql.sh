#!/bin/bash

IMAGE="mysql:8"
if ! docker image inspect "$IMAGE" &>/dev/null; then
    echo "Pulling $IMAGE..."
    docker pull "$IMAGE"
fi

docker run -d --rm -e 'MYSQL_ROOT_PASSWORD=PassW0rd' -p 3306:3306 --name mysql_stdac "$IMAGE"
