# Fixed Income Stratified Sampling Rebalance

### Overview
The FI-SSR is a C++ engine for the Index Fixed Income (IFI) space. It automates the portfolio construction process by generating buy/sell order lists that align a sampled portfolio with a target benchmark's risk profile.

This project addresses the specific challenge of Fixed Income Index Tracking, where full replication is often impossible due to liquidity constraints. It utilises Stratified Sampling to match key risk dimensions such as Duration, Convexity, and Sector Exposure.

### Features
Stratified Sampling Logic
: Groups a bond universe into "Strata" (Sectors/Ratings) and selects representative bonds to minimise tracking error.

Risk Vector Alignment
: Optimises the portfolio to match a target benchmark's Contribution to Duration (CTD).

Event-Based Architecture
: Can be integrated into an automated rebalancing pipeline.