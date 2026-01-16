#####################
apollo5_band_s8
#####################

Overview
========

This is the main project file for the apollo5_band_s8 screenless wristband.

This project is based on the Zephyr RTOS and targets the `apollo510_evb` board,
customized via the `app.overlay` file.

Requirements
============

- Zephyr SDK
- west

Building and Flashing
=====================

.. code-block:: sh

   west build -b apollo510_evb skg_proj/apollo5_band_s8
   west flash