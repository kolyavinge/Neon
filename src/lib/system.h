#pragma once

#include <lib/Assert.h>
#include <lib/Numeric.h>
#include <lib/Object.h>
#include <lib/String.h>
#include <lib/collections/Array.h>
#include <lib/collections/Collection.h>
#include <lib/collections/Dictionary.h>
#include <lib/collections/List.h>
#include <lib/collections/Set.h>
#include <lib/collections/Span.h>
#include <lib/collections/comparators.h>
#include <lib/exceptions.h>

// аргумент ф-ции будет использован для записи
#define output

// аргумент ф-ции будет использован для чтения и записи
#define inoutput

#define DENY_COPYING(className) \
    className(const className&) = delete; \
    className& operator=(const className&) = delete
