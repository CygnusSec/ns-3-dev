/* -*- Mode:C++; c-file-style:"gnu"; indent-tabs-mode:nil; -*- */
/*
 * Copyright (c) 2020 University of Padova, Dep. of Information Engineering, SIGNET lab.
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License version 2 as
 * published by the Free Software Foundation;
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, write to the Free Software
 * Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA  02111-1307  USA
 */


#include <ns3/log.h>
#include <ns3/double.h>
#include <cmath>
#include "antenna-model.h"
#include "three-gpp-antenna-model.h"


namespace ns3 {

NS_LOG_COMPONENT_DEFINE ("ThreeGppAntennaModel");

NS_OBJECT_ENSURE_REGISTERED (ThreeGppAntennaModel);


ThreeGppAntennaModel::ThreeGppAntennaModel (void)
/*  : m_verticalBeamwidthDegrees {65},
    m_horizontalBeamwidthDegrees {65},
    m_aMax {30},
    m_slaV {30},
    m_geMax {8.0}   //Try to see if I can find the params for 17 dBis in 3GPP*/
{}


ThreeGppAntennaModel::~ThreeGppAntennaModel (void)
{}

TypeId
ThreeGppAntennaModel::GetTypeId ()
{
  static TypeId tid = TypeId ("ns3::ThreeGppAntennaModel")
    .SetParent<AntennaModel> ()
    .SetGroupName ("Antenna")
    .AddConstructor<ThreeGppAntennaModel> ()
    .AddAttribute ("Vertical3dBBeamwidth",
                   "Vertical 3dB Beamwidth of the antenna element in degrees",
                   DoubleValue (65),
                   MakeDoubleAccessor (&ThreeGppAntennaModel::SetVerticalBeamwidth,
                                       &ThreeGppAntennaModel::GetVerticalBeamwidth),
                   MakeDoubleChecker<double> (0.0, 360))
    .AddAttribute ("Horizontal3dBBeamwidth",
                   "Horizontal 3dB Beamwidth of the antenna element in degrees",
                   DoubleValue (65),
                   MakeDoubleAccessor (&ThreeGppAntennaModel::SetHorizontalBeamwidth,
                                       &ThreeGppAntennaModel::GetHorizontalBeamwidth),
                   MakeDoubleChecker<double> (0.0, 360))
    .AddAttribute ("aMax",
                   "The maximum attenuation of the antenna element in dB",
                   DoubleValue (30),
                   MakeDoubleAccessor (&ThreeGppAntennaModel::SetMaxAttenuation,
                                       &ThreeGppAntennaModel::GetMaxAttenuation),
                   MakeDoubleChecker<double> ())
    .AddAttribute ("Slav",
                   "The side-lobe attenuation in the vertical direction of the"
                   "antenna element in dB",
                   DoubleValue (30),
                   MakeDoubleAccessor (&ThreeGppAntennaModel::SetSlaV,
                                       &ThreeGppAntennaModel::GetSlaV),
                   MakeDoubleChecker<double> ())
    .AddAttribute ("GeMax",
                   "Maximum directional gain of an antenna element in dBi",
                   DoubleValue (8.0),
                   MakeDoubleAccessor (&ThreeGppAntennaModel::SetAntennaElementGain,
                                       &ThreeGppAntennaModel::GetAntennaElementGain),
                   MakeDoubleChecker<double> ())
  ;
  return tid;
}

void
ThreeGppAntennaModel::SetVerticalBeamwidth (double verticalBeamwidth)
{
  m_verticalBeamwidthDegrees = verticalBeamwidth;
  std::cout << "ThreeGppAntennaModel Set verticalBeamwidth: " << verticalBeamwidth << std::endl;
  std::cout << "ThreeGppAntennaModel Set m_verticalBeamwidthDegrees: " << m_verticalBeamwidthDegrees << std::endl;

}

void
ThreeGppAntennaModel::SetHorizontalBeamwidth (double horizontalBeamwidth)
{
  m_horizontalBeamwidthDegrees = horizontalBeamwidth;
}

double
ThreeGppAntennaModel::GetVerticalBeamwidth () const
{
  return m_verticalBeamwidthDegrees;
}

double
ThreeGppAntennaModel::GetHorizontalBeamwidth () const
{
  return m_horizontalBeamwidthDegrees;
}

void
ThreeGppAntennaModel::SetSlaV (double slav)
{
  m_slaV = slav;
}

double
ThreeGppAntennaModel::GetSlaV () const
{
  return m_slaV;
}

void
ThreeGppAntennaModel::SetMaxAttenuation (double aMax)
{
  m_aMax = aMax;
}

double
ThreeGppAntennaModel::GetMaxAttenuation () const
{
  return m_aMax;
}

void
ThreeGppAntennaModel::SetAntennaElementGain (double geMax)
{
  m_geMax = geMax;
}

double
ThreeGppAntennaModel::GetAntennaElementGain () const
{
  return m_geMax;
}


double
ThreeGppAntennaModel::GetGainDb (Angles a)
{
  NS_LOG_FUNCTION (this << a);

  double phiDeg = RadiansToDegrees (a.GetAzimuth ());
  double thetaDeg = RadiansToDegrees (a.GetInclination ());

  NS_ASSERT_MSG (-180.0 <= phiDeg && phiDeg <= 180.0, "Out of boundaries: phiDeg=" << phiDeg);
  NS_ASSERT_MSG (0.0 <= thetaDeg && thetaDeg <= 180.0, "Out of boundaries: thetaDeg=" << thetaDeg);

  // compute the radiation power pattern using equations in table 7.3-1 in
  // 3GPP TR 38.901
  double vertGain = -std::min (m_slaV, 12 * pow ((thetaDeg - 90) / m_verticalBeamwidthDegrees, 2)); // vertical cut of the radiation power pattern (dB)
  double horizGain = -std::min (m_aMax, 12 * pow (phiDeg / m_horizontalBeamwidthDegrees, 2)); // horizontal cut of the radiation power pattern (dB)

  double gainDb = m_geMax - std::min (m_aMax, -(vertGain + horizGain));  // 3D radiation power pattern (dB)

  NS_LOG_DEBUG ("gain=" << gainDb << " dB");
  return gainDb;

}


}

