python-casacore
===============

Python-casacore is a set of Python bindings for `casacore <https://code.google.com/p/casacore/>`_,
a c++ library used in radio astronomy. Python-casacore replaces the old
`pyrap <https://code.google.com/p/pyrap/>`_.


The python-casacore documentation can be found on `casacore.github.io/python-casacore <http://casacore.github.io/python-casacore>`_.

Build status
------------

.. image:: https://github.com/casacore/python-casacore/actions/workflows/linux.yml/badge.svg
    :target: https://github.com/casacore/python-casacore/actions/workflows/linux.yml
.. image:: https://github.com/casacore/python-casacore/actions/workflows/osx.yml/badge.svg
    :target: https://github.com/casacore/python-casacore/actions/workflows/osx.yml


Installation
============

Binary wheels
-------------

We distribute binary manylinux2014 for Linux, which requires pip >= 19.3. To
install python-casacore from a binary wheel run::

    $ pip install python-casacore


Debian & Ubuntu
---------------

python-casacore is now part of Debian and Ubuntu and can be installed using apt::

    $ sudo apt-get install python3-casacore


from source
-----------

install these requirements:

* `Casacore <https://github.com/casacore/casacore/>`__
* `Boost-python <http://www.boost.org/libs/python/doc/>`_
* `numpy <http://www.numpy.org/>`_
* `cfitsio <http://heasarc.gsfc.nasa.gov/fitsio/>`_
* `wcslib <https://www.atnf.csiro.au/people/mcalabre/WCS/>`_
* `pip <https://bootstrap.pypa.io/get-pip.py>`_

On ubuntu you can install these with::

    $ apt-get install casacore-dev libboost-python-dev python3-numpy \
        libcfitsio3-dev wcslib-dev python3-pip

* The master branch requires casacore 3.9.0 or later. If your distribution ships
  an older version, you have to build casacore yourself.

* compile and install::

    $ pip install --no-binary python-casacore python-casacore

* or if you are installing from the source repository::

    $ pip install .

* If the compilation fails you might need to help the compiler find the paths
  to the boost and casacore libraries and headers. You can control this with
  the `CMAKE_ARGS` environment variable. For example::

    $ CMAKE_ARGS="-DCASACORE_ROOT_DIR=/path/to/casacore" pip install .

* If your casacore does not have all its libraries (because it was built with
  the CMake option `MODULE`), you can choose which python-casacore modules to
  build. The default is all of them. For example::

    $ CMAKE_ARGS="-DPYTHON_CASACORE_MODULES=quanta;measures" pip install .

  All modules need the `python3` library of casacore. Furthermore, `quanta`
  needs `casa`; `fitting` and `functionals` need `scimath`; `measures` needs
  `measures`; `images` needs `images`; and `tables` needs `tables`, `ms`,
  `meas`, and `derivedmscal`. The Python code of `tables` and `measures` uses
  `quanta`, and that of `fitting` uses `functionals`.

Support
=======

if you have any problems, suggestions or questions please open an issue on the
python-casacore github issue tracker.

Credits
=======

* `Ger van Diepen <gervandiepen@gmail.com>`_
* `Malte Marquarding <Malte.Marquarding@gmail.com>`_
* `Gijs Molenaar <gijs@pythonic.nl>`_
* `Tammo Jan Dijkema <dijkema@astron.nl>`_
