/* -*- Mode: C++; c-default-style: "k&r"; indent-tabs-mode: nil; tab-width: 2; c-basic-offset: 2 -*- */

/* libstaroffice
* Version: MPL 2.0 / LGPLv2+
*
* The contents of this file are subject to the Mozilla Public License Version
* 2.0 (the "License"); you may not use this file except in compliance with
* the License or as specified alternatively below. You may obtain a copy of
* the License at http://www.mozilla.org/MPL/
*
* Software distributed under the License is distributed on an "AS IS" basis,
* WITHOUT WARRANTY OF ANY KIND, either express or implied. See the License
* for the specific language governing rights and limitations under the
* License.
*
* Major Contributor(s):
* Copyright (C) 2026 Caolán McNamara
*
*
* All Rights Reserved.
*
* For minor contributions see the git repository.
*
* Alternatively, the contents of this file may be used under the terms of
* the GNU Lesser General Public License Version 2 or later (the "LGPLv2+"),
* in which case the provisions of the LGPLv2+ are applicable
* instead of those above.
*/

#ifndef EMBEDDEDOBJECT_HXX
#define EMBEDDEDOBJECT_HXX

#include <librevenge-generators/RVNGDummyDrawingGenerator.h>
#include <librevenge-generators/RVNGDummyPresentationGenerator.h>
#include <librevenge-generators/RVNGDummySpreadsheetGenerator.h>
#include <librevenge-generators/RVNGDummyTextGenerator.h>

#include <librevenge/librevenge.h>

#include <libstaroffice/libstaroffice.hxx>

//! decodes an embedded object that the library has encoded, as a consumer of its output does
void decodeEmbeddedObject(const librevenge::RVNGPropertyList &propList);

//! a text generator which decodes the embedded objects it receives
class DecodingTextGenerator final : public librevenge::RVNGDummyTextGenerator
{
public:
  void insertBinaryObject(const librevenge::RVNGPropertyList &propList) final
  {
    decodeEmbeddedObject(propList);
  }
};

//! a spreadsheet generator which decodes the embedded objects it receives
class DecodingSpreadsheetGenerator final : public librevenge::RVNGDummySpreadsheetGenerator
{
public:
  void insertBinaryObject(const librevenge::RVNGPropertyList &propList) final
  {
    decodeEmbeddedObject(propList);
  }
};

//! a drawing generator which decodes the embedded objects it receives
class DecodingDrawingGenerator final : public librevenge::RVNGDummyDrawingGenerator
{
public:
  void drawGraphicObject(const librevenge::RVNGPropertyList &propList) final
  {
    decodeEmbeddedObject(propList);
  }
};

//! a presentation generator which decodes the embedded objects it receives
class DecodingPresentationGenerator final : public librevenge::RVNGDummyPresentationGenerator
{
public:
  void drawGraphicObject(const librevenge::RVNGPropertyList &propList) final
  {
    decodeEmbeddedObject(propList);
  }
};

inline void decodeEmbeddedObject(const librevenge::RVNGPropertyList &propList)
{
  if (!propList["librevenge:mime-type"] || !propList["office:binary-data"])
    return;
  const librevenge::RVNGString type=propList["librevenge:mime-type"]->getStr();
  if (type=="image/stoff-odg") {
    librevenge::RVNGBinaryData data(propList["office:binary-data"]->getStr());
    DecodingDrawingGenerator generator;
    STOFFDocument::decodeGraphic(data, &generator);
  }
  else if (type=="image/stoff-ods") {
    librevenge::RVNGBinaryData data(propList["office:binary-data"]->getStr());
    DecodingSpreadsheetGenerator generator;
    STOFFDocument::decodeSpreadsheet(data, &generator);
  }
}

#endif

// vim: set filetype=cpp tabstop=2 shiftwidth=2 cindent autoindent smartindent noexpandtab:
