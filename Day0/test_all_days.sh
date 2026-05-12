#!/bin/bash
# Execute this file in a year directory (e.g. in ../2017/) to test every day

run_parallel() {
  local max_nb_procs nb_jobs
  max_nb_procs=$(nproc --ignore=2)
  nb_jobs="\j"

  for i in {1..25}; do
    while ((${nb_jobs@P} >= max_nb_procs)); do
      wait -n
    done
    $1 "$i" &
  done
  wait
}

make_target() {
  cd ./Day"$1" 2>/dev/null || return
  [ -h Makefile ] || ln -s ../../Day0/Makefile Makefile
  make --question && return
  echo "Building day $1"
  make --quiet
  echo "Day $1 built!"
}

download_input() {
  [[ -d ./Day"$1" && ! -f ./Day"$1"/input ]] || return
  echo "  Getting input $1"
  ../Day0/download_input.sh "$1"
}

main() {
  echo "Making all targets..."
  run_parallel make_target

  echo "Downloading inputs..."
  run_parallel download_input

  echo "Executing !"
  for i in {1..25}; do
    (
      cd ./Day"$i" 2>/dev/null || return
      echo "Day $i"
      ./main
      ./main -s
      echo
    )
  done
}

main
