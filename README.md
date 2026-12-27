# Celcius-Driver

> **Status: Work in Progress (WIP)** — Core API and implementation are actively being built and may change without notice.

A lightweight, non-blocking Arduino driver for DS18 1-Wire temperature sensors (`Arduino-Driver.cxx`).

## Goals
* Explicit status and CRC8 error handling instead of magic sentinel values
* Non-blocking temperature conversion flow
* Minimal, modern C++ footprint

## Current Progress
* [x] Initial driver skeleton (`Arduino-Driver.cxx`)
* [ ] Multi-sensor ROM scanning & bus management
* [ ] Configurable resolution (9–12 bit)
* [ ] Example sketches and basic tests

## Dependencies
* Arduino core
* `OneWire` library
