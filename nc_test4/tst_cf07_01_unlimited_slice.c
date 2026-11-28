/* This is a netCDF-C research regression candidate.
   See COPYRIGHT for conditions of use.

   Research regression for CF07-01: a whole-variable read must agree with a
   direct hyperslab read when an unlimited dimension is not leading.
*/

#include <config.h>
#include <nc_tests.h>
#include "err_macros.h"

#define FILE_NAME "tst_cf07_01_unlimited_slice.nc"

int
main(void)
{
    int ncid, varid;
    int dimids[4];
    size_t start[4] = {0, 350, 0, 0};
    size_t count[4] = {3, 1, 1, 1};
    int written[3] = {1, 2, 3};
    int direct[3] = {0, 0, 0};
    int all[3 * 351] = {0};

    printf("\n*** Testing whole-variable and direct reads with a non-leading unlimited dimension.\n");

    if (nc_create(FILE_NAME, NC_NETCDF4 | NC_CLOBBER, &ncid)) ERR;
    if (nc_def_dim(ncid, "sample", 3, &dimids[0])) ERR;
    if (nc_def_dim(ncid, "time", NC_UNLIMITED, &dimids[1])) ERR;
    if (nc_def_dim(ncid, "lat", 1, &dimids[2])) ERR;
    if (nc_def_dim(ncid, "lon", 1, &dimids[3])) ERR;
    if (nc_def_var(ncid, "sample", NC_INT, 4, dimids, &varid)) ERR;
    if (nc_put_vara_int(ncid, varid, start, count, written)) ERR;
    if (nc_close(ncid)) ERR;

    if (nc_open(FILE_NAME, NC_NOWRITE, &ncid)) ERR;
    if (nc_inq_varid(ncid, "sample", &varid)) ERR;
    if (nc_get_var_int(ncid, varid, all)) ERR;
    if (nc_get_vara_int(ncid, varid, start, count, direct)) ERR;
    for (int sample = 0; sample < 3; sample++) {
        if (all[sample * 351 + 350] != written[sample]) ERR;
        if (direct[sample] != written[sample]) ERR;
        if (all[sample * 351 + 350] != direct[sample]) ERR;
    }
    if (nc_close(ncid)) ERR;

    SUMMARIZE_ERR;
    FINAL_RESULTS;
}
